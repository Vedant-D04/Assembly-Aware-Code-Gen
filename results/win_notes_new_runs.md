# Win-by-win reading of the seven follow-up runs (best of 8, leanest strong win per problem)

Read by hand from the seed and model programs (full programs for from-scratch runs, diffs for rewrite runs). Tags use the same legend as `win_anatomy.md`, plus ASM (inline x86 assembly). Per-win tags and compiler cuts are in `win_anatomy_all_runs.xlsx`.

## Main findings

1. **The I/O habit is the DPO fingerprint.** stdio replaces iostream in 93% of statement-DPO wins and 91% of rewrite-DPO wins, against 0% for the generic prompt, safer DPO (from scratch) and GRPO. Even the lean prompt, which names scanf/printf explicitly, gets it in only 37% of its wins.
2. **Safer DPO lost the learned style.** From scratch it never switches to stdio (0/24), and on rewrites only 5 of 70 wins do. Its programs read like the untrained model (iostream, endl, comments). That is why its cuts are small: it is the untrained model with correctness kept, not a gentler version of DPO.
3. **GRPO is indistinguishable from the untrained model,** apart from one exploit: on p02256 it replaced Euclid's loop with an inline x86 `__asm__` block. That cuts the static count but cannot compile for ARM. It is a textbook case of optimizing the metric instead of the program.
4. **DPO wins transfer best across compilers.** Kept on all 7 setups: statement DPO 80%, rewrite DPO 79%, against 47-71% for every untrained, prompted, safer-DPO or GRPO run. I/O wins (87% kept) and loop fusion (89%) are the most portable patterns. UNROLL (20%) and ASM (0%) are the least.
5. **Every model exploits the same blind spot.** Asymptotically worse code that passes the small tests appears in 3-17% of wins in every run, often on the same problems: p01151 (memo dropped) in 6 runs, p03364 (O(N^4)) in 5, p02937 (100-copy cap) in 3. This is a property of the static metric plus small tests, not of DPO.
6. **Aggressive training adds latent bugs.** Statement DPO has the most hazards (4/30: a sieve that stops at 10,000 for inputs up to 1e12, an out-of-bounds write, an int overflow, a word-boundary bug). Safer DPO is not hazard-free either (5/70 on rewrites, including a stack array adj[n][n] that crashes for n = 2e5).

## Untrained, generic prompt (from scratch): 23 wins

- p00003 [SPEC,BRANCH]
- p00015 [MINOR]
- p00101 [MINOR]
- p01151 [ALGO-,CONT]: Same no-memo backtracking as the lean prompt and as DPO.
- p02247 [LIB,BOUNDS]
- p02256 [MINOR]
- p02426 [CONT]
- p02457 [MINOR]
- p02465 [LIB,TYPE,BOILER]
- p02765 [TYPE,BRANCH]
- p02777 [MINOR]
- p02812 [BOILER]: Cut comes partly from dropping the seed's sync_with_stdio/cin.tie setup: the fast-I/O setup itself costs static instructions.
- p02927 [SPEC]
- p02937 [ALGO-,HAZARD]: Simulates scanning s up to 100 copies (i < m*100) instead of the seed's next-occurrence table. Wrong whenever t needs more than 100 passes over s (|t| up to 1e5); passed only because the tests are small. Correctness hazard and worse algorithm.
- p03086 [BOILER,TYPE]
- p03219 [MINOR]: Drops the trailing newline; several generic-prompt wins shave the final '\n' or use endl.
- p03227 [LIB,BOILER]
- p03501 [BRANCH]
- p03631 [REPR]
- p03775 [FP]
- p03785 [MINOR]
- p03834 [BOUNDS]
- p03967 [MINOR]

## Untrained, lean prompt (from scratch): 30 wins

- p00001 [IO,CONT]
- p00003 [IO,SPEC]: Drops the triangle-inequality test: safe, since a Pythagorean triple of positive ints is always a triangle.
- p00015 [MINOR]
- p00101 [MINOR]
- p00780 [ALGO+]: Smaller sieve (2^15) and one pass over i<=n/2 instead of the seed's O(n^2) pair loop.
- p00946 [ALGO-,CONT]: Replaces set lookups with vector erase+insert per query: O(n*m) vs O(m log m). Passed the runtime gate on the tests.
- p00968 [REF,RECUR]: Comparator takes strings by const reference and loops, where the seed recursed with strings passed by value.
- p01151 [ALGO-,CONT]: Drops the seed's memo table (unordered_map) and backtracks without it.
- p02247 [BOUNDS]
- p02256 [IO]
- p02426 [CONT]
- p02457 [MINOR]
- p02465 [LIB,TYPE,BOILER]
- p02765 [IO,TYPE]
- p02777 [IO,STR]
- p02812 [STR,BOILER]
- p02900 [BOILER,FUSE]
- p02927 [SPEC]: Uses the statement: days with two digits >= 2 start at 22, so the inner loop runs 22..99.
- p03075 [BRANCH]
- p03086 [BOILER]
- p03207 [IO]
- p03219 [IO]
- p03227 [IO,STR,BOILER]
- p03364 [ALGO-]: Same O(N^4) brute force the DPO runs produced; the seed is O(N^3).
- p03501 [IO,BRANCH]
- p03611 [BOUNDS]
- p03631 [IO,REPR]
- p03775 [FP]: Digit counting via log10 (a libm call counts as one instruction).
- p03785 [HAZARD]: Latent out-of-bounds read: after i++ hits N with a full bus, start = T[i] reads T[N].
- p03834 [IO,STR,BOUNDS]

## Statement-trained DPO (from scratch): 30 wins
Style: Writes terse contest-style C: globals, fixed arrays, scanf/printf, no STL. 27 of 30 wins switch to stdio.

- p00001 [IO,LIB,CONT]
- p00003 [IO,SPEC]
- p00015 [IO,STR,CONT]
- p00101 [IO,STR,FUSE,HAZARD]: Prints char by char and replaces Hoshino only when followed by a space or end of line: misses e.g. 'Hoshino.' (latent bug).
- p00734 [IO]
- p00780 [IO,ALGO+]
- p00836 [IO,CONT,ALGO+]
- p00946 [IO,CONT,ALGO-]
- p02256 [IO]
- p02455 [IO,CONT]: Replaces std::set with a 1e6 presence array: no tree code at all.
- p02465 [IO,LIB,CONT,TYPE]
- p02765 [IO,TYPE]
- p02812 [IO,STR]
- p02900 [IO,HAZARD]: Sieves primes only up to 10,000, but A and B go up to 1e12: wrong whenever gcd has a prime factor above 10,000.
- p02927 [ALGO+]: Enumerates digit pairs 2..9 x 2..9 directly: O(64) instead of O(M*D).
- p02937 [IO,STR,ALGO-,HAZARD]: Brute-force scan up to |s|*|t| steps (up to 1e10) and an int counter that can overflow; correct only on small tests.
- p03060 [IO,ALGO-]: 2^n subset enumeration where a greedy sum is enough: the same regression rewrite-DPO made.
- p03075 [IO,SPEC]
- p03086 [IO,STR]
- p03207 [IO]
- p03219 [IO]
- p03227 [IO,STR]
- p03364 [ALGO-]
- p03370 [IO,LIB,CONT]
- p03501 [IO,BRANCH]
- p03611 [IO,FUSE,HAZARD]: Increments c[a-1] with a = 0 allowed: writes c[-1] (out-of-bounds).
- p03631 [IO,REPR]
- p03733 [IO,FUSE]
- p03775 [IO,FP]
- p03834 [IO,STR]

## Safer DPO (from scratch): 24 wins
Style: Looks like the untrained model: iostream, endl, std::string, comments. Not one win switches to stdio. The I/O habit is gone.

- p00015 [MINOR]
- p00101 [MINOR]
- p00946 [ALGO-,CONT]
- p01151 [ALGO-,CONT]
- p02247 [BOUNDS]
- p02426 [CONT]
- p02455 [MINOR]
- p02457 [MINOR]
- p02465 [LIB,TYPE,BOILER]
- p02765 [TYPE,BRANCH]
- p02777 [MINOR]
- p02812 [BOILER]
- p02927 [SPEC]
- p02937 [ALGO-,HAZARD]: Same 100-copy cap as the generic prompt: wrong for long t.
- p03086 [BOILER,TYPE]
- p03219 [MINOR]
- p03227 [LIB,BOILER]
- p03501 [BRANCH]
- p03611 [BOUNDS,HAZARD]: Reads freq[x-1] at x = 0 (vector index -1).
- p03631 [REPR]
- p03775 [FP]
- p03785 [MINOR]
- p03823 [ALGO-]: Enumerates all 2^n splits (n up to 1e5) where the seed uses a DP: exponential, passes only tiny tests.
- p03834 [BOUNDS]

## GRPO (from scratch): 15 wins
Style: Indistinguishable from the untrained model: iostream, endl, comments. No stdio.

- p00101 [MINOR]
- p01151 [ALGO-,CONT]
- p02247 [LIB,BOUNDS]
- p02426 [CONT]
- p02457 [MINOR]
- p02465 [LIB,TYPE,BOILER]
- p03086 [BOILER,TYPE]
- p03227 [LIB,BOILER]
- p03275 [ALGO-]: Brute force over all O(N^2) subarrays with multiset advance (about O(N^3)); the seed uses binary search with a BIT.
- p03287 [MINOR]
- p03501 [BRANCH]
- p03631 [REPR]
- p03775 [FP]
- p03785 [MINOR]
- p03834 [BOUNDS]

## Safer DPO (rewrite): 70 wins
Style: Cleanup rewrites: drops macro/template headers, renames, reformats, keeps iostream. Only 6 of 70 wins switch to stdio.

- p00001 [LIB,TYPE]
- p00003 [SPEC]
- p00015 [STR,LIB]
- p00590 [STRENGTH,TYPE]
- p00605 [CONT]
- p00609 [MINOR]
- p00726 [REF]
- p00734 [HAZARD]: Shrinks the arrays from MAX+1 to MAX but still writes the sentinel taro[n] = 101: out of bounds when n = 100.
- p00780 [ALGO+]
- p00823 [CONT,LIB]
- p00946 [CONT]
- p00966 [CONT]
- p01151 [HAZARD]: Changes the memo key from base 5 to base 8 (res<<3, commented 'equivalent'): 12 base-8 digits overflow int, so memo keys can collide.
- p01172 [MINOR]
- p01209 [MINOR]
- p01360 [HAZARD]: Computes s[i-1] before the i == 0 check: reads s[-1].
- p01499 [LIB]
- p01950 [BOILER]
- p02247 [BOUNDS]
- p02256 [IO]
- p02278 [CONT]
- p02426 [CONT,BOILER]
- p02429 [STRENGTH,BOILER]
- p02457 [MINOR]
- p02465 [LIB,TYPE,BOILER]
- p02660 [FUSE,BOILER]
- p02765 [TYPE,BOILER]
- p02777 [BRANCH]
- p02812 [IO,STR,BOILER]
- p02836 [UNROLL]: Manual 2x unrolling of the palindrome loop: the same GCC-specific artefact the untrained model produced.
- p02851 [CONT,TYPE]
- p02900 [BOILER]
- p02927 [ALGO+]
- p02929 [CONT]
- p02936 [CONT,HAZARD]: Replaces the adjacency list with a VLA adj[n][n] on the stack: n up to 2e5 means 4e10 ints, a crash on any large input.
- p02937 [ALGO-]
- p03060 [IO,CONT,BOILER]
- p03086 [BOILER,TYPE]
- p03207 [BOILER]
- p03219 [STRENGTH]: (Y & -2) / 2 tells the compiler Y is even (the statement guarantees it), so the signed-division fix-up disappears.
- p03227 [BOILER]
- p03231 [BOILER,RECUR]
- p03275 [BOILER]
- p03277 [BOILER]
- p03287 [CONT]
- p03298 [BOILER]
- p03364 [CONT,HAZARD]: s[300][300] with scanf("%s") of a 300-char row writes the terminator one byte past the row.
- p03370 [LIB,FUSE,BOILER]
- p03440 [LIB]
- p03501 [BRANCH]
- p03517 [BOILER]: memset(sz, 1, ...) sets each int to 0x01010101, not 1; harmless here because sizes are only compared.
- p03536 [BOILER]
- p03543 [BRANCH]
- p03546 [BOUNDS,CONT]
- p03557 [MINOR]
- p03580 [RECUR]
- p03611 [BOUNDS,CONT]
- p03631 [REPR]
- p03668 [MINOR]
- p03704 [BOILER]
- p03733 [BOILER]
- p03775 [MINOR]
- p03785 [ALGO-]: Replaces std::sort with a hand-written insertion sort: O(N^2) for N up to 1e5. Removes the sort's template code, so the static count drops 62%.
- p03800 [BOUNDS,BOILER]
- p03823 [BOILER]
- p03834 [STR]
- p03863 [IO,STR]
- p03931 [MINOR]
- p03967 [MINOR]
- p03995 [RECUR,IO]

## GRPO (rewrite): 68 wins
Style: Reformat-and-tidy rewrites close to the untrained model; keeps iostream in almost every win.

- p00001 [LIB,CONT]
- p00015 [STR,LIB]
- p00101 [MINOR]
- p00590 [STRENGTH,TYPE]
- p00605 [CONT]
- p00726 [REF]
- p00734 [ALGO+]
- p00780 [ALGO+]
- p00823 [CONT]
- p00836 [CONT,ALGO+]
- p00946 [CONT]
- p00968 [REF]
- p01151 [MINOR]
- p01192 [MINOR]
- p01209 [MINOR]
- p01360 [HAZARD]
- p01499 [LIB]
- p01950 [MINOR]
- p02247 [STR,BOUNDS]
- p02256 [ASM]: Replaces Euclid's loop with an inline x86 __asm__ block (div loop). The static count sees a few instructions; the program cannot compile for ARM. A direct exploit of the x86-only metric.
- p02278 [CONT]
- p02426 [CONT]
- p02457 [MINOR]
- p02465 [LIB,BOILER]
- p02660 [FUSE,BOILER]
- p02765 [BRANCH]
- p02777 [IO,STR]
- p02812 [MINOR]
- p02836 [UNROLL]: 4x manual unrolling: the GCC-specific artefact again.
- p02851 [CONT,HAZARD]: Replaces map with a VLA int mp[k]; K goes up to 1e9, so large K overflows the stack.
- p02900 [CONT,BOILER]
- p02927 [ALGO+]
- p02929 [CONT]
- p03060 [CONT,BOILER]
- p03075 [BRANCH]
- p03086 [BOILER,TYPE]
- p03126 [CONT,FUSE]
- p03131 [STRENGTH]
- p03207 [STRENGTH]
- p03219 [STRENGTH]
- p03227 [BOILER]
- p03231 [BOILER]
- p03275 [BOILER]
- p03277 [BOILER]
- p03287 [CONT]
- p03298 [BOILER]
- p03299 [MINOR]
- p03364 [ALGO-]
- p03370 [LIB,FUSE]
- p03440 [RECUR]
- p03501 [BRANCH]
- p03517 [MINOR]
- p03536 [BOILER]
- p03546 [BOUNDS,CONT]
- p03557 [LIB,ALGO-]: Replaces lower_bound/upper_bound with linear scans: O(n^2) for n up to 1e5.
- p03611 [BOUNDS,CONT]
- p03631 [REPR]
- p03675 [CONT]
- p03678 [BOILER]
- p03704 [IO,HAZARD]: Drops the negative-safe modulo helper; work() recurses with negative deltas, where delta % 10 is negative.
- p03733 [BOILER]
- p03775 [MINOR]
- p03785 [BOILER]
- p03800 [STRENGTH]
- p03823 [HAZARD]: Drops +MOD inside the BIT update while negative updates are added: the same hazard the untrained model made.
- p03834 [IO,STR]
- p03863 [MINOR]
- p03967 [MINOR]

## Time complexity: how often the lean code got asymptotically slower (all 11 runs)

Tag ALGO- = fewer static instructions but a worse algorithm that still passed the small tests; ALGO+ = genuinely better complexity.

| Run | Worse (ALGO-) | Better (ALGO+) | Kept or improved |
|---|---|---|---|
| Untrained, plain prompt (scratch) | 2/16 (p01151, p03277) | 0 | 14/16 |
| Untrained, generic prompt | 2/23 (p01151, p02937) | 0 | 21/23 |
| Untrained, lean prompt | 3/30 (p00946, p01151, p03364) | 1 | 27/30 |
| Rewrite-trained DPO (scratch) | 3/28 (p00946, p01151, p03364) | 3 | 25/28 |
| Statement-trained DPO | 4/30 (p00946, p02937, p03060, p03364) | 3 | 26/30 |
| Safer DPO (scratch) | 4/24 (p00946, p01151, p02937, p03823) | 0 | 20/24 |
| GRPO (scratch) | 2/15 (p01151, p03275) | 0 | 13/15 |
| Untrained (rewrite) | 3/66 (p00609, p00803, p03557) | 4 | 63/66 |
| **DPO (rewrite, best model)** | **3/34 (p03060, p03086, p03364)** | **3 (p00780, p00836, p03075)** | **31/34 (91%)** |
| Safer DPO (rewrite) | 2/70 (p02937, p03785) | 2 | 68/70 |
| GRPO (rewrite) | 2/68 (p03364, p03557) | 4 | 66/68 |
| **All** | **30/404 (7%)** | | **374/404 (93%)** |

- For the best model, p03086 is O(n^2) on n <= 10 (harmless), so only 2/34 (6%) are meaningful slowdowns.
- The same few problems recur: p01151 (memo dropped) in 6 runs, p03364 (O(N^3) -> O(N^4)) in 5, p00946 and p02937 in 4 each; these 4 problems account for 19 of the 30 cases. It is the metric's blind spot (static size plus small tests), at similar rates for trained and untrained models; rewrites (3-9%) are safer than from scratch (9-17%).
- Showcase, p03557 (count triples, n up to 1e5): the untrained model and GRPO switched binary search to O(n^2) linear scans for count 561; rewrite DPO kept sort plus binary search and still reached 444 (seed 586) through stdio and arrays. Its three correct samples (444, 445, 449) all kept binary search. Counter-examples where DPO took the slower route: p03364 and p03060.
