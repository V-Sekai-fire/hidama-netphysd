/*
 * NetphysReferee.h
 *
 * This source file is part of the FoundationDB open source project
 *
 * Copyright 2013-2026 Apple Inc. and the FoundationDB project authors
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// The referee: the serializable authority commits on an island's cubes, over the NetphysTxn concept.
// rebacApply decides GRAB/TAKE/STATE/RELEASE on the holds (9), owner (4) and clock (5) rows; doGuardedCommit
// is the guest's read-check-write on one authority key. Both keep 1020 (not_committed) a terminal, observed
// CONFLICT that never goes through onError, so the zero-forks proof can see the conflict.
#ifndef FDBSERVER_NETPHYS_NETPHYSREFEREE_H
#define FDBSERVER_NETPHYS_NETPHYSREFEREE_H
#pragma once

#include "logicstore/INetphysTxn.h"
#include "island/NetphysKeys.h"

#include <coroutine>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace netphys {

// The referee outcomes the guest / wire observe (HidamaWt.cpp:28, FlowRVStore.cpp doGuardedCommit).
enum Outcome : int { OUT_COMMITTED = 0, OUT_DENIED = 1, OUT_CONFLICT = 2, OUT_ERR = 3 };

// The authority action codes the wire carries (NetphysWire.h WireOp; HidamaWt.cpp:27).
enum AuthAction : int { ACTION_GRAB = 0, ACTION_TAKE = 1, ACTION_STATE = 2, ACTION_RELEASE = 3 };

// The authority rows a cube's STATE frame carries: the controls of its holder (tag 4, 0 when none) and its
// clock (tag 5).
struct CubeAuthority {
	uint32_t owner = 0;
	uint64_t clock = 0;
};

/*
 * rebacApply — the REBAC authority commit of Authority.lean (holds=9, owner/controls=4, clock=5), generic
 * over the seam-A Txn. The 1020 (not_committed) branch stays terminal CONFLICT -- never routed through
 * onError -- so the conflict is observable (the zero-forks proof). A RELEASE clears the controls with the
 * hold, as releaseTxn hands them back to the server: netphysd simulates a thrown cube itself, so the
 * thrower keeps no authority over it. A commit reports the controls and the clock it wrote through
 * r_committed, so netphysd keeps the rows without reading them back.
 */
template <class Txn>
typename Txn::template Result<int> rebacApply(Txn& p_txn,
                                              uint32_t p_zone,
                                              uint32_t p_gid,
                                              uint32_t p_player,
                                              int p_action,
                                              CubeAuthority* r_committed = nullptr) {
	try {
		std::optional<ByteString> holds = co_await p_txn.get(keys::authKey(9, p_zone, p_gid));
		std::optional<ByteString> owner = co_await p_txn.get(keys::authKey(4, p_zone, p_gid));
		std::optional<ByteString> clock = co_await p_txn.get(keys::authKey(5, p_zone, p_gid));
		uint64_t clockValue = clock.has_value() ? keys::parseU64(*clock) : 0;
		uint32_t controller = owner.has_value() ? keys::parseU32(*owner) : 0;
		bool blocked = holds.has_value() && keys::parseU32(*holds) != p_player; // held by another
		if (p_action == ACTION_GRAB || p_action == ACTION_TAKE) {
			if (blocked) {
				co_return OUT_DENIED;
			}
			if (p_action == ACTION_GRAB) {
				p_txn.set(keys::authKey(9, p_zone, p_gid), keys::valueU32(p_player));
			}
			p_txn.set(keys::authKey(4, p_zone, p_gid), keys::valueU32(p_player)); // a grab takes controls too
			controller = p_player;
		} else if (p_action == ACTION_STATE) {
			if (controller != p_player) {
				co_return OUT_DENIED;
			}
			p_txn.set(keys::authKey(2, p_zone, p_gid), keys::valueU32(p_player)); // stand-in transform
		} else { // RELEASE
			if (!(holds.has_value() && keys::parseU32(*holds) == p_player)) {
				co_return OUT_DENIED;
			}
			p_txn.clear(keys::authKey(9, p_zone, p_gid));
			p_txn.clear(keys::authKey(4, p_zone, p_gid)); // the controls go with the hold
			controller = 0;
		}
		p_txn.set(keys::authKey(5, p_zone, p_gid), keys::valueU64(clockValue + 1));
		co_await p_txn.commit();
		if (r_committed != nullptr) {
			*r_committed = CubeAuthority{ controller, clockValue + 1 };
		}
		co_return OUT_COMMITTED;
	} catch (TxnError& error) {
		if (error.code == TXN_NOT_COMMITTED) {
			co_return OUT_CONFLICT; // 1020: the observed conflict, terminal (never onError)
		}
		co_return OUT_ERR;
	}
}

// Clear the rows rebacApply decides on for one cube: the stand-in transform (2), owner (4), clock (5) and
// holds (9). The caller commits.
template <class Txn>
void clearAuthority(Txn& p_txn, uint32_t p_zone, uint32_t p_gid) {
	p_txn.clear(keys::authKey(2, p_zone, p_gid));
	p_txn.clear(keys::authKey(4, p_zone, p_gid));
	p_txn.clear(keys::authKey(5, p_zone, p_gid));
	p_txn.clear(keys::authKey(9, p_zone, p_gid));
}

// Non-authority writes the guest staged for its next guarded commit, in order (nullopt value = a clear).
// They live on the host, not in the transaction, so every attempt re-applies them.
using StagedWrites = std::vector<std::pair<ByteString, std::optional<ByteString>>>;

// The referee guarded read-check-write. Carve: FlowRVStore.cpp doGuardedCommit, over Txn&. A transient
// (1007/1009/1021) replays via onError, 1020 (not_committed) is the terminal observed CONFLICT, and 1101
// (cancelled) always rethrows. Mode 0 takes the key for p_writer, mode 1 only checks, mode 2 releases it.
// Returns OUT_COMMITTED / OUT_DENIED / OUT_CONFLICT, and empties r_pending on each.
template <class Txn>
typename Txn::template Result<int> doGuardedCommit(Txn& p_txn,
                                                   StagedWrites& r_pending,
                                                   ByteView p_authKey,
                                                   uint32_t p_writer,
                                                   uint64_t p_mode) {
	ByteString authKey(p_authKey);
	for (;;) {
		int transient = 0;
		try {
			std::optional<ByteString> current = co_await p_txn.get(authKey);
			uint32_t holder = current.has_value() ? keys::parseU32(*current) : 0;
			bool allow = (p_mode == 0) ? (holder == 0 || holder == p_writer) : (holder == p_writer);
			if (!allow) {
				p_txn.reset();
				r_pending.clear();
				co_return OUT_DENIED;
			}
			for (std::pair<ByteString, std::optional<ByteString>> const& staged : r_pending) {
				if (staged.second.has_value())
					p_txn.set(staged.first, *staged.second);
				else
					p_txn.clear(staged.first);
			}
			if (p_mode == 0)
				p_txn.set(authKey, keys::valueU32(p_writer));
			else if (p_mode == 2)
				p_txn.clear(authKey);
			co_await p_txn.commit();
			p_txn.reset();
			r_pending.clear();
			co_return OUT_COMMITTED;
		} catch (TxnError& error) {
			if (error.code == TXN_OPERATION_CANCELLED)
				throw; // 1101: never swallowed
			if (error.code == TXN_NOT_COMMITTED) {
				p_txn.reset();
				r_pending.clear();
				co_return OUT_CONFLICT; // 1020: terminal, the observed conflict (fork-count==0 proof)
			}
			transient = error.code; // co_await is forbidden in a catch handler: onError after
		}
		co_await p_txn.onError(transient); // 1007/1009/1021: transient -> replay the attempt
	}
}

} // namespace netphys

#endif // FDBSERVER_NETPHYS_NETPHYSREFEREE_H
