# The logic API over HTTP/3, version 1

> Part of the [hidama design](../hidama-design.md). The API a client such as the Ecto adapter
> (`adapters/driver`, `Hidama.EctoAdapter`) uses to read and write the relational store
> ([`RelationalStore.lean`](../../domain/spec/Hidama/RelationalStore.lean)) through the server's
> microKanren evaluator (V-Sekai-fire/hidama-netphysd#57). Tracking issue:
> V-Sekai-fire/hidama-netphysd#59. Golden vectors:
> [`corpus/wire-v1.txt`](../../domain/spec/corpus/wire-v1.txt).

There is no SQL and no FDB client in the BEAM. A client sends goals and facts. The server evaluates
the goals against the store in one FDB transaction and commits the facts in one FDB transaction.

## Session and streams

- **Transport.** WebTransport over HTTP/3 (draft-ietf-webtrans-http3). The client sends an extended
  CONNECT to path `/hidama/v1` and offers the subprotocol `hidama.v1` in `WT-Available-Protocols`.
  The server refuses a session that does not offer `hidama.v1`.
- **One bidirectional stream per request.** The client opens a stream, writes one request frame,
  and sends FIN. The server writes zero or more `answers` frames and then one terminal frame, and
  sends FIN. Requests on separate streams are independent, so a slow query does not block another
  request (no head-of-line blocking).
- **TLS.** The client verifies the server's certificate. A client never turns verification off by
  default.
- **Datagrams** are not used by version 1.

## Frames

A frame is a 4-byte big-endian length `n` (`n ≤ 16 MiB`), then `n` bytes that are one FDB tuple,
packed as [`Tuple.lean`](../../domain/spec/Hidama/Tuple.lean) packs it. QUIC delivers a stream in
chunks of any size, and a packed tuple does not mark its own end, so the length prefix is required.
A frame whose bytes do not unpack is `malformed`.

So every atom on the wire is a tuple element with the store's encoding, and the store's corpora
(`store-tuple-v1.txt`, `store-rows-v1.txt`) apply to the wire unchanged. The element families are the
store's: bytes, string, nested tuple, integer (±(2^64 − 1)), double, boolean. There is no null:
an absent attribute is an absent row (see `RelationalStore.lean`).

## Terms

A term is a nested tuple with a tag, so a variable, an atom and a pair cannot be mistaken for one
another, and a store column of the nested family (the `schema` row's `key_columns`) stays an atom.

| Term | Tuple | Meaning |
|------|-------|---------|
| atom | `(0, e)` | the one element `e`; atoms are equal when their packed bytes are equal |
| variable | `(1, n)` | the logic variable at de Bruijn level `n` |
| pair | `(2, car, cdr)` | a cons of two terms |

A list of terms (key columns, value columns, a projection) is a nested tuple of terms.

Variables are numbered by **de Bruijn level**. A query declares `v` variables, levels `0 … v − 1`
(the outermost `call/fresh`). A `fresh k` goal entered at depth `d` binds levels `d … d + k − 1`
inside its body. A variable at a level not in scope is `malformed`.

Note for V-Sekai-fire/hidama-netphysd#57: the issue writes a pair as a nested tuple (`0x05`). On the
wire a pair carries tag 2 instead, because an atom may itself be a nested tuple. The kernel can keep
its own representation; this tagging is the wire's.

## Goals

A goal is a nested tuple whose first element is a string tag.

| Goal | Tuple | Meaning |
|------|-------|---------|
| unify | `("==", t, u)` | microKanren `==` |
| fresh | `("fresh", k, g)` | `call/fresh` `k` times around `g` |
| conjunction | `("conj", g …)` | `bind`, left to right; `("conj")` succeeds once |
| disjunction | `("disj", g …)` | interleaving `mplus`, right-associated; `("disj")` fails |
| relation | `("relation", r, keys, values)` | the rows of relation `r` in the request's space whose key columns unify with `keys` and value columns with `values` |
| negation | `("not", g)` | succeeds once, binding nothing, when `g` has no answer under the current substitution |
| comparison | `("compare", op, t, u)` | `op` is `"<"`, `"<="`, `">"`, `">="` or `"!="`; `t` and `u` must be ground, and compare in tuple order (by packed bytes) |

- **Suspensions** are at `relation` and `fresh`: evaluating either returns an immature stream.
  Forcing one suspension costs one unit of fuel, as #57 specifies. Because `mplus` swaps when its
  first stream is immature, `("disj", ("relation", …), ("==", …))` yields the unification's answer
  first. The answer order is the interleaving order and is pinned by the kernel.
- **A relation goal reads in key order.** The server turns the longest ground prefix of `keys` into
  one FDB range read of `(space, r, prefix…)`, so a bound key is a point or prefix read, never a full
  scan. A row matches only if its value has as many columns as `values`.
- **Negation is stratified.** A `not` sees the store, never an answer of the query it is in. Its body
  may bind only its own `fresh` variables.
- Unknown tags answer `unsupported` with the tag. Aggregates, ordering and other forms the Ecto
  adapter needs are added as new tags in later versions of this document.

## Requests

### query

`("query", 1, space, v, goal, projection, options)`

The server evaluates `goal` with `v` fresh variables at one read version, and sends the
`projection` of each answer, reified. Options are a nested tuple of `(name, value)` pairs:

| Option | Default | Meaning |
|--------|---------|---------|
| `("limit", n)` | server's | at most `n` answers in this response; more answers end with `more` |
| `("fuel", n)` | server's | fuel budget; out of fuel is `fuel_exhausted` |
| `("read_version", rv)` | latest | read the store as of `rv` (FDB `setReadVersion`) |

**Reification.** An answer is a nested tuple of terms, one per projection term, with every bound
variable replaced by its value. A variable left unbound is reified as `(1, k)`, where `k` numbers the
unbound variables of that answer in order of first appearance (microKanren's `_.k`). The Ecto adapter
reads an unbound projected variable as `nil`.

### resume

`("resume", 1, continuation)`

The continuation is the one a `more` frame carried. In version 1 it is
`(query, read_version, sent)`: the original query tuple, the read version of its first page, and the
number of answers already sent. The server evaluates the query again at that read version and skips
`sent` answers. This is correct because the answer order is pinned, and it keeps the server stateless.
FDB keeps a read version for about 5 s, so a page later than that answers `transaction_too_old`, and
the client restarts the query. A query whose page would pass FDB's 5 s or 10 MB transaction limits
ends its page early with `more`; it never runs one transaction past them.

### commit

`("commit", 1, space, v, options, checks, operations)`

One commit is one FDB transaction. Options: `("read_version", rv)` (default: the transaction's own).

**Checks** run first, inside the transaction, in order. Each is `(kind, goal)`, evaluated with no
variables in scope (so the goal starts with its own `fresh`):

| Kind | Fails when | Use |
|------|-----------|-----|
| `"none"` | the goal has an answer | unique constraint, insert of an existing key |
| `"some"` | the goal has no answer | foreign key, update or delete of a row that must exist |
| `"reads"` | never fails itself | read-conflict ranges only |

The ranges every check reads become the transaction's read-conflict ranges, evaluated at
`read_version`. So a commit whose read version is older than another commit that wrote one of those
keys fails with `conflict`, as FDB's `not_committed` (1020) does. This is how a client transaction
that read at `rv` (a `done` frame names it) commits serializably later.

**Operations** run in order after the checks pass. `v` declares the variables that `allocate` binds;
every other term in an operation must be ground.

| Operation | Tuple | Effect |
|-----------|-------|--------|
| assert | `("assert", r, keys, values)` | sets the row `(space, r, keys…)` to `(version, values…)`, where `version` is `r`'s latest catalogued version |
| retract | `("retract", r, keys)` | clears that row |
| retract prefix | `("retract_prefix", r, prefix)` | clears every row of `r` whose key starts with `prefix` (one FDB range clear) |
| allocate | `("allocate", n, r)` | binds level `n` to one more than the largest integer first key column of `r` (1 when `r` is empty) |

Rows of relation 0 are `schema` rows, so a relation is created by a commit, and the server applies
`Catalog.add` from `RelationalStore.lean` to it. A `schema` row cannot be retracted in version 1.
An `allocate` reads the end of `r`, so two commits that allocate in one relation conflict; this is
serial by design until a measured need says otherwise.

### subscribe

Reserved for a later step (the hidama server's tier-1 API). Version 1 answers `unsupported`.

## Responses

| Frame | Terminal | Meaning |
|-------|----------|---------|
| `("answers", (answer …))` | no | a batch of reified answers |
| `("more", continuation)` | yes | the page is full; send `resume` |
| `("done", read_version)` | yes | no more answers; the read version the query read at |
| `("committed", version, (value …))` | yes | the commit version, and each `allocate`'s value in operation order |
| `("error", code, (detail …))` | yes | the request failed; a commit wrote nothing |

## Errors

| Code | Detail | Cause |
|------|--------|-------|
| `malformed` | | a frame that does not unpack, or a tuple that is not a request |
| `unsupported_version` | the versions the server speaks | the request's version is unknown |
| `unsupported` | the tag | a request kind, goal, check or operation the server does not have |
| `unknown_relation` | `r` | no `schema` row catalogues `r` in this space |
| `nonconforming` | `r` | an asserted row does not fit its relation's layout |
| `catalog_refused` | `r`, version | a `schema` row that `Catalog.add` refuses, or a retracted `schema` row |
| `instantiation` | | a comparison of a variable, or an operation term that is not ground |
| `fuel_exhausted` | | the fuel ran out |
| `check_failed` | the check's index | a `none` check with an answer, or a `some` check without one |
| `conflict` | | FDB `not_committed` (1020): a read-conflict range was written after the read version |
| `transaction_too_old` | | FDB `transaction_too_old` (1007): the read version is gone |
| `too_large` | | FDB `transaction_too_large` (2101) |

## Golden vectors

[`corpus/wire-v1.txt`](../../domain/spec/corpus/wire-v1.txt) is generated by `lake exe wire-corpus`
from [`Hidama/WireCases.lean`](../../domain/spec/Hidama/WireCases.lean), and CI fails if the
committed file differs. Every byte comes from the spec's `pack`. The answers in it are written by
hand in `WireCases.lean`, because the microKanren kernel (V-Sekai-fire/hidama-netphysd#57) is not
specified yet; when it is, #57 computes them from the kernel and the hand-written answers become a
differential. Versions in the vectors are those of a fresh store: version 0 after `reset`, and each
commit adds one. A server on FDB is checked with versions masked.

## Not in this contract

How Ecto tables map onto relations (one relation per table or one per column, how nullable columns
and keyless tables are laid out) is the adapter's choice and lives in the adapter's documentation.
It decides the shape that the `weft_fdb` SQLite data is migrated into, so it is an owner decision.
