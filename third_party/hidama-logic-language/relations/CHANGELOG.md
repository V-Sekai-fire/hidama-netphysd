# Changelog: the growth frontier of vsrel

Each round of frontier learning (the frontier-learning skill): what was tried, whether frontier success rose, and what
was kept. The frontier is `vsrel_feed growth` (feed/Feed/Growth.lean): levels are input families of the shrubbery
lexer and grouping, eight seeds each, sizes 128 to 1024 run in one piece; success is fixed before each round. The map
of what to try is notes/complexity.md.

## Round 4: a `conde`'s branch chosen by its guard (not kept)

Branch `dev/conde-select` (2f038b7): `disj_select` in Search.lean reads each branch's guard (`x == c`, `x != c`, or
`x == c` lowered through `math/eq` into a boolean slot) and, when the slot is bound, evaluates only the branch that can
match. Answers unchanged: the examples, the FlatZinc problems, and the lexer and grouping of every source equal the
C++ reader's. The pre-select runtime is the planted runtime. Grouping, flat, seed 0, at 132 to 1028 tokens: steps a
token 1957 to 2098 before, 1288 to 1479 after; heap a token 23k to 26k before, 20k to 23k after. One 1028-token run
still outgrows the 24M-word heap, so grouping stays 0/8 and frontier success stays 32/64. Not kept: the heap is
copying terms into tables and answers (#3), not branches. Next on the map: #3, a global trie.

## Round 3: a wall-time gate (#35)

The runtime's linear table lookup made time grow as the square of the input while steps and heap stayed linear, so
round 2's success definition (answers equal the C++ reader's; step and heap exponents at most 1.2) passed it. Success
now also needs the wall-time exponent at most 1.2, and the build from before the call trie is a planted runtime that
must fail. Result, eight seeds: the four lexer levels 8/8 (time exponents 0.88 to 0.95); the planted runtime fails
every lexer seed (time exponents 1.44 to 1.51); the list-fed planted lane fails every seed. Grouping's four levels
stay 0/8: its time and steps are linear, but at about 26k heap words a token one 1024-token run outgrows the heap.
Frontier success 32/64. Next on the map: #4, branch selection for `conde` (most of grouping's steps and heap a token).

## Round 2: the call trie (#34)

`table_find` (65% of a grouping run's time) became a call trie of array-mapped tries with lazy expansion. Answers
unchanged; wall time doubles with the input (the lexer's time exponent 0.90, was 1.45); heap +1 to 2%. Kept. The
frontier's success did not yet measure time, so this round's rise shows only in round 3.

## Round 1: the lexer a character at a time (#33)

The list-recursive lexer copied the rest of the line into every tabled call: steps and heap ×3.2 to ×4.3 a doubling.
`lex_feed` reads a character at a time with seven numbers of state, fed as a balanced tree. The four lexer levels 0/8
to 8/8 (step exponents 0.86 to 0.98, heap 0.88 to 1.00); the same step fed as a list, the planted lane, fails every
seed. Grouping 0/8 (heap at 1024 tokens). Kept.
