# How the Ecto adapter lays out tables and queries

> Part of the [hidama design](../hidama-design.md). The adapter side of
> [the logic API](ecto-wire-v1.md): how `Hidama.EctoAdapter` stores an Ecto schema as base facts and
> turns Ecto queries into goals. Tracking issue: V-Sekai-fire/hidama-netphysd#59.

## The store is microKanren relations

The store holds facts and rules (see [the model](ecto-wire-v1.md#the-model-microkanren-relations)).
This document fixes only the shape of the facts that an Ecto schema becomes. Rules the adapter needs
(sorts, folds) are data in the `rule` relation, like any other rule.

## Base facts are in ETNF (owner decision, 2026-12-05)

Each Ecto schema's columns are split into base relations that are in essential tuple normal form:

In the words of this document, not the paper's: a relation schema is in ETNF when no legal instance
of it can hold a redundant tuple, one that the schema's functional and join dependencies force to be
there; and a schema is in ETNF if and only if it is in BCNF and some component of every explicit join
dependency of it is a superkey. Source: H. Darwen, C. J. Date and R. Fagin, "A normal form for
preventing redundant tuples in relational databases", *Proceedings of the 15th International
Conference on Database Theory (ICDT 2012)*, pp. 114–126, doi:10.1145/2274576.2274589.

A schema is split into one relation per column only when ETNF requires it, which it does not for a
table in BCNF whose keys are all simple keys. So:

- **One relation per table.** Its `schema` row names it after the table (`prefix.table` with a
  prefix). Its key columns are the primary key.
- **A table with no primary key** gets a hidden integer key column `_row`, allocated by the server.
  An SQL table without a key is a bag; a relation is a set, and the hidden key keeps duplicate rows
  apart.
- **A table that is not in BCNF**, or has a join dependency that no key implies, is decomposed on
  that dependency. Ecto migrations do not declare such dependencies, so the adapter takes each table
  as one relation; the `weft_fdb` migration checks the 25 schemas of contract-zone-backend by hand.

## Nil without NULL

There are no NULLs. ETNF constrains dependencies between columns, not the values a column can hold,
so it permits an optional column to stay in the row. A non-key column is an **option**: the nested
tuple `()` when the value is absent, `(v)` when it is `v`. That is a value of an option type, not a
NULL, and not a sentinel taken from `v`'s own domain, so no decomposition is needed for optional
columns. `where: is_nil(p.title)` unifies the column with `()`.

For the owner: `RelationalStore.lean` says "an absent attribute is a missing satellite row, never a
null or a sentinel", written for the platform's lease relation. The option column follows the ETNF
decision instead; the two should be reconciled in that sentence.

In version 1 every non-key column is an option, and its catalog family is nested (`0x05`), because the
catalog does not record a migration's `null: false` yet. The constraints slice stores `null: false`
columns bare, in their own family.

## Types

| Ecto type | Element |
|-----------|---------|
| `:id`, `:integer`, `:bigint`, references | integer |
| `:string`, `:text` | string |
| `:binary`, `:binary_id`, `:uuid` | bytes (a UUID is its 16 bytes) |
| `:boolean` | boolean |
| `:float` | double |
| `:decimal` | string (the decimal's text); its order is a sort rule, not byte order |
| `:date` | integer days since 1970-01-01 |
| `:time`, `:time_usec` | integer microseconds since midnight |
| `:naive_datetime(_usec)`, `:utc_datetime(_usec)` | integer microseconds since 1970-01-01T00:00:00 (UTC) |
| `:map`, `{:map, _}` | string (JSON text) |
| `{:array, t}` | nested tuple of `t`'s elements |

Times are integers, so their tuple order is their time order.

## Queries are goals

| Ecto | Goal |
|------|------|
| `from p in Post` | `("relation", posts, keys, values)` with one variable per column |
| `where: p.f == ^v`, `and` | `==` of the column's variable with the value (an option `(v)` for a non-key column) before the relation goal, so a bound key is a point read |
| `where: is_nil(p.f)` | `==` with `()` |
| `or` | `disj` |
| `join` | a variable shared by two relation goals |
| `select` | the projection |
| `limit`, `offset` | the query options `take` and `drop` (`run n`) |
| `order_by` on the key columns | the relation's key order |
| `order_by` on other columns | a sort relation, written as rules |
| aggregates, `group_by` | a fold relation over the list from `collect` |

Slice 1 (insert, get, update, delete) uses the first three rows. Each later slice adds rows and
raises the parity ratchet.

## Migrations (slice 1)

The minimal path that lets `Ecto.Migrator` run, and no more:

- `create table` and `create_if_not_exists table` commit the table's `schema` row, guarded by a
  `none` check on its name, with an `allocate` for its relation id. A second `create` of the same name
  fails with "relation already exists".
- `create index` is accepted and does nothing: a relation goal already reads in key order, and a
  secondary index is a later slice (an index relation kept by the same commit).
- `schema_migrations` is an ordinary table, so `Ecto.Migrator` records versions through the same
  insert and query paths.
- There are no DDL transactions (`supports_ddl_transaction?` is false), and `lock_for_migrations` runs
  the migration without a lock, since the stub serializes commits.
- Every other DDL command (`alter`, `drop`, `rename`, constraints) raises, naming the command. They
  come in later slices, each with the parity tests it makes pass.
