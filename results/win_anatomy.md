# Anatomy of the wins: what the models actually changed

Scope: all 144 best-of-8 strong wins (the leanest strong win per problem). Base from scratch 16, DPO from scratch 28, base rewrite 66, DPO rewrite 34. Each win was read by hand next to its seed (the typical human solution). Per-win notes are in `win_notes.md`, and one row per win with tags and per-compiler cuts is in `win_anatomy.xlsx`. Portability numbers are static only: GCC 13 -O3/-O2/-Os, Clang 18 -O3/-O2, and ARM64 GCC/Clang -O3.

## Headline

DPO learned one dominant habit plus a set of data-structure habits, and both carry across compilers. The base model mostly tidies code and sometimes games GCC-specific behaviour.

| Pattern (share of wins) | Base scratch | DPO scratch | Base rewrite | DPO rewrite |
|---|---|---|---|---|
| I/O collapse: iostream to stdio | 0% | 21% | 11% | **91%** |
| std::string to char array | 0% | 4% | 3% | **26%** |
| Container flattened or removed | 12% | 11% | 14% | **24%** |
| Loops fused or data streamed | 0% | 0% | 8% | **15%** |
| Boilerplate removed | 25% | 14% | 12% | 38% |
| Genuine algorithmic improvement | 0% | 11% | 6% | 9% |
| Asymptotically worse (blind spot) | 12% | 11% | 5% | 9% |
| GCC-specific unroll artefact | 0% | 0% | 5% | 0% |
| Cosmetic or negligible | 12% | 25% | 15% | **0%** |
| Wins kept on all 7 compiler setups | 50% | 64% | 48% | **79%** |
| Median cut vs seed (GCC -O3) | 9.4% | 18.7% | 13.8% | 45.1% |

## Pattern 1: I/O collapse (the main thing DPO learned)

Each `cin >> x` or `cout << y` is its own library call with its own argument setup, so a line with five fields costs five calls. One `scanf`/`printf` with a format string replaces the whole chain with a single call. In a minimal a+b program this alone takes 26 instructions down to 22, and the saving repeats at every I/O site.

- p03075, DPO rewrite, 84 to 24 (71%): six `std::cin >>` lines become one `scanf("%d%d%d%d%d%d", ...)`, plus the insight in pattern 4.
- p03834, DPO rewrite, 65 to 12 (82%): `string` + `.at()` + `cout` become `char s[19]; scanf; s[5]=s[13]=' '; puts(s);`.
- p00001: DPO rewrite (106, 63% cut) vs base rewrite (163, 43% cut). The base found the better algorithm (single-pass top-3 instead of a sort) but kept `cin`/`cout`. DPO kept a simpler swap loop but switched I/O, and it ends up 35% leaner.

This is why DPO wins port well. A library call counts the same on every compiler and architecture, so I/O-driven wins are kept on all 7 setups 84% of the time.

## Pattern 2: Flatten the data

Abstractions that generate code are swapped for plain memory:
- `std::string` to `char[]` (26% of DPO rewrite wins).
- `vector<vector<int>>` with `.at()` to a static 2D array (p03546, 417 to 133).
- `std::bitset<64>` to `uint64_t` (p02426).
- `calloc`/`free` per test case to static arrays (p00605).
- `set_difference` with `inserter` into a vector, replaced by a two-pointer merge that prints directly (p02465, 407 to 79). All four runs found this one.

## Pattern 3: Fuse and stream

Instead of storing input and then looping over it, DPO computes while reading:
- p03733 (93 to 41): an array plus sentinel becomes a two-variable streaming loop.
- p03370 (172 to 65): `accumulate` + `min_element` + a template reader become one loop.
- p03546: a counter array disappears because the answer accumulates during the read.

## Pattern 4: Real algorithmic insight (minority, but real)

- p00780 Goldbach (DPO rewrite and scratch, base rewrite): an O(π(n)²) prime-pair double loop becomes a single loop `i <= n/2` that checks `isPrime[n-i]`.
- p03075 (DPO rewrite): ten pairwise distance checks become one check, `e - a > k`, using the guarantee that coordinates increase.
- p00836 (DPO rewrite): early `break` once the running sum passes n.
- p03536 (base rewrite): initialises only the n×n part of a 5050×5050 DP table.

## Pattern 5: Base-model-specific tricks

- Pass by `const&` (p00968, 533 to 185 from one signature change).
- Recursion to iteration in disjoint-set (union-find) find (p03440, p03517).
- Removing `#define _GLIBCXX_DEBUG` (p03800).
- Manual strength reduction (`/2` to `>>1`).
- **Manual loop unrolling that stops GCC's auto-vectoriser** (p02836, p02927). These look like big wins under the training compiler but reverse elsewhere. p02836 is a 53% cut under the NYU GCC 11 but **−75% under GCC 13 -O3**. This is metric gaming tied to one compiler version, and DPO does not do it.

## Honest limitations (keep these in the report)

1. **Static-count blind spot.** In 11 of the 144 wins (5 to 12% per run), the program has fewer static instructions but a worse algorithm. Examples:
   - p03060 (DPO): an O(n) greedy becomes a 2ⁿ subset brute force.
   - p03364 (both DPO runs independently): the human's O(n³) "shift one axis, multiply by n" insight becomes O(n⁴).
   - p00946 (DPO scratch): a set becomes a linked list with linear `find`.
   - p01151 (both scratch runs): memoisation is dropped.
   - p00609 and p03557 (base rewrite): binary search becomes linear scans.

   All of them passed the paired runtime gate, because the test inputs are small. This motivates a dynamic or complexity-aware term in future work.
2. **Two latent correctness hazards the tests missed.**
   - p02777 (DPO rewrite) compares only the first letter of two strings.
   - p03823 (base rewrite) drops a `+MOD` in a step that can go negative.
3. **libm substitution.** `floor(log10(x))+1` replaces integer digit loops (p03775, in base and DPO). One `call` counts as one instruction but costs more at run time.

## Evidence that DPO learned a style, not memorised answers

The from-scratch DPO model, which never saw the human code, independently lands on the same solutions as the DPO rewrite model: the same two-pointer merge (p02465), the same n/2 Goldbach loop (p00780), the same O(n⁴) brute force (p03364), and the same log10 digit count (p03775). The base model's from-scratch output is textbook C++ (iostream with endl, std::string, helper functions, comments), and 0% of its wins use stdio.
