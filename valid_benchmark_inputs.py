"""Problem-specific valid runtime cases with independent expected answers."""

import random
from collections import Counter, deque


def trunc_div(value, divisor):
    return (1 if value >= 0 else -1) * (abs(value) // divisor)


def addmul_answer(array, queries, lower, upper):
    if not 1 <= len(array) <= 200000 or not 1 <= len(queries) <= 200000:
        raise ValueError("N/Q outside p02089 constraints")
    if not -(2**63) < lower <= upper < 2**63 or any(abs(v) > 10**9 for v in array):
        raise ValueError("Initial values or output bounds outside p02089 constraints")
    counts = Counter(array)
    state = {v: v for v in counts}
    for kind, x, s, t in queries:
        if kind not in (1, 2) or not 0 <= x < 2**63 or not 1 <= s <= 10**9 or not 1 <= t <= 10**9:
            raise ValueError("Invalid p02089 query")
        for initial, value in state.items():
            if kind == 1 and value >= x:
                value = t * (value + s)
            elif kind == 2 and value <= x:
                value = trunc_div(value - s, t)
            # Check every intermediate value for every distinct initial value.
            if abs(value) >= 2**63:
                raise ValueError("p02089 intermediate arithmetic exceeds signed 64-bit range")
            state[initial] = value
    return sum(counts[v] for v in counts if lower <= state[v] <= upper)


def coin_answer(target, coins):
    if not 1 <= target <= 50000 or not 1 <= len(coins) <= 20:
        raise ValueError("n/m outside p02314 constraints")
    if 1 not in coins or len(set(coins)) != len(coins) or any(not 1 <= c <= 10000 for c in coins):
        raise ValueError("Invalid p02314 denominations")
    # Independent shortest-path oracle: each edge adds one coin.
    distance = [-1] * (target + 1)
    distance[0] = 0
    queue = deque([0])
    while queue:
        current = queue.popleft()
        for coin in coins:
            following = current + coin
            if following <= target and distance[following] == -1:
                distance[following] = distance[current] + 1
                if following == target:
                    return distance[following]
                queue.append(following)
    raise ValueError("Unreachable target despite denomination 1")


def generate_cases(problem, directory, seed=42):
    directory.mkdir(parents=True, exist_ok=False)
    rng = random.Random(seed)
    cases = []

    def save(label, text, answer, dimensions, oracle):
        inp, out = directory / (label + ".in"), directory / (label + ".out")
        inp.write_text(text)
        out.write_text(str(answer) + "\n")
        cases.append({"input_path": str(inp), "output_path": str(out), "label": label,
                      "dimensions": dimensions, "expected_output_source": oracle, "generated_valid": True})

    if problem == "p02089":
        values = [-10**9, -1000000, -33, -9, -3, -1, 0, 1, 2, 3, 8, 9, 33, 1000000, 10**9]
        cycle = [(1, 0, 1, 2), (2, 10**12, 2, 2), (1, 3, 1, 1), (2, 2, 1, 1)]
        for label, n, q in [("small_mixed", 16, 12), ("medium", 2000, 2000),
                            ("large_array", 200000, 32), ("many_queries", 32, 200000),
                            ("balanced_workload", 20000, 20000)]:
            array = [rng.choice(values) for _ in range(n)]
            queries = [cycle[i % len(cycle)] for i in range(q)]
            lower, upper = -10, 10
            answer = addmul_answer(array, queries, lower, upper)
            text = f"{n} {q} {lower} {upper}\n" + " ".join(map(str, array)) + "\n"
            text += "".join(" ".join(map(str, query)) + "\n" for query in queries)
            save(label, text, answer, {"N": n, "Q": q}, "Python exact integer simulation over distinct input values")
        for label, array, queries, lower, upper in [
            ("negative_truncation", [-7, -3, -1, 0, 1, 3, 7], [(2, 0, 1, 2), (1, 0, 2, 3), (2, 100, 1, 2)], -3, 3),
            ("large_64bit_bounds", [0, 1, 2, 3] * 8, [(1, 0, 10**9, 10**9)], 10**18, 10**18 + 3 * 10**9),
        ]:
            answer = addmul_answer(array, queries, lower, upper)
            text = f"{len(array)} {len(queries)} {lower} {upper}\n" + " ".join(map(str, array)) + "\n"
            text += "".join(" ".join(map(str, query)) + "\n" for query in queries)
            save(label, text, answer, {"N": len(array), "Q": len(queries)}, "Python exact integer simulation over distinct input values")
    elif problem == "p02314":
        definitions = [("small", 55, [1, 5, 10, 50]), ("non_greedy", 15, [1, 7, 8]),
                       ("medium", 5000, [1, 3, 7, 13, 29, 47, 113, 499]),
                       ("max_target_one_coin", 50000, [1]),
                       ("max_target_dense", 50000, list(range(1, 21))),
                       ("max_target_sparse", 50000, [1] + sorted(rng.sample(range(2, 10001), 19)))]
        for label, target, coins in definitions:
            answer = coin_answer(target, coins)
            save(label, f"{target} {len(coins)}\n" + " ".join(map(str, coins)) + "\n", answer,
                 {"n": target, "m": len(coins)}, "Python breadth-first shortest-path search")
    else:
        raise ValueError("Valid generation is supported only for p02089 and p02314; other problems need their own constraint-aware generator")
    return cases
