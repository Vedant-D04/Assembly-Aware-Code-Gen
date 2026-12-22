"""Did the distilled model carry CodeNet optimization techniques over to MultiPL-E? Regex feature profiles of
programs (CodeNet training targets vs MultiPL-E greedy answers), technique tags on leaner answers vs base-plain,
and code similarity to GPT-OSS. Heuristic. Usage: python3 bench_tools/style_transfer.py DIR (analysis.tgz extracted)."""
import json, re, sys, glob, difflib, statistics as st
from collections import Counter, defaultdict
sys.path.insert(0, __import__("os").path.dirname(__import__("os").path.abspath(__file__)))
import multipl_bench as mb
R = sys.argv[1] if len(sys.argv) > 1 else "/tmp/an"  # folder where analysis.tgz was extracted
rows = mb.problems()

def strip_comments(c):
    c = re.sub(r"//[^\n]*", "", c); return re.sub(r"/\*.*?\*/", "", c, flags=re.S)

FEATS = {
 "vector": r"\bvector\s*<", "set/map": r"\b(?:unordered_)?(?:set|map|multiset|multimap)\s*<",
 "sort": r"\b(?:std::)?(?:sort|stable_sort)\s*\(", "to_string/stringstream": r"\bto_string\s*\(|stringstream",
 "string building": r"\bstring\s+\w+\s*(?:;|=\s*\"\")|\+=\s*['\"]|push_back\s*\(\s*'", "reserve": r"\.reserve\s*\(",
 "C array": r"\b(?:int|long|long long|char|bool|double|unsigned)\s+\w+\s*\[\s*\w+\s*\]",
 "bit ops": r"<<|>>|(?<![&|])[&|^](?![&|=])|__builtin_", "const ref param": r"const\s+[\w:<>, ]+&",
 "early exit in loop": r"(?:for|while)\s*\([^)]*\)[^{;]*\{[^{}]*\b(?:return|break)\b",
 "nested loop": r"(?:for|while)\s*\([^)]*\)\s*\{[^{}]*(?:for|while)\s*\(",
 "static_cast": r"static_cast<", "constexpr": r"\bconstexpr\b", "std::move": r"std::move",
 "scanf/printf/getchar": r"\b(?:scanf|printf|getchar|putchar|getchar_unlocked|fread)\b",
 "algorithm call": r"std::(?:accumulate|count|find|any_of|all_of|max_element|min_element|reverse|rotate|remove_if|unique)\b",
}
def feats(code):
    c = strip_comments(code)
    return {k: bool(re.search(v, c)) for k, v in FEATS.items()}

def load_gen(arm):
    out = {}
    for f in glob.glob(f"{R}/bench/multipl-e-v1/gen/{arm}/*.json"):
        r = json.load(open(f)); pid = r["problem"]
        g = [a for a in r["answers"] if a["draw"] == 0][0]
        out[pid] = mb.solution_code(g["text"], rows[pid])
    return out

arms = ["base-plain", "rl-r3-efficient", "distill-efficient", "gptoss120b-efficient"]
codes = {a: load_gen(a) for a in arms}
scores = {json.load(open(f))["problem"]: json.load(open(f)) for f in glob.glob(f"{R}/bench/multipl-e-v1/scores-v6/*.json")}

def greedy_prog(pid, arm):
    rec = scores[pid]; a = [x for x in rec["answers"] if x["arm"] == arm and x["draw"] == 0]
    if not a or not a[0]["program"]: return None
    return rec["programs"].get(a[0]["program"])
def cost(p):
    if not p or p.get("large_verdict") != "correct": return None
    return (p.get("instructions") or {}).get("function")
passes = lambda p: bool(p) and p.get("status") == "passes_tests"

train = [json.load(open(f"{R}/sft/runs/expert-iter.UMQOh4/distill/training-run/dataset.json"))["records"]][0]
train_codes = [mb.extract_cpp(r["solution"]) for r in train]

def rate(cs):
    n = len(cs); c = Counter()
    for x in cs:
        for k, v in feats(x).items(): c[k] += v
    return {k: round(100 * c[k] / n, 1) for k in FEATS}, n

print("== A. Style profile: % of programs with each feature (greedy answers that pass tests) ==")
profiles = {"codenet-train-targets": rate(train_codes)}
for a in arms:
    profiles[a] = rate([codes[a][p] for p in rows if codes[a].get(p) and passes(greedy_prog(p, a))])
hdr = list(profiles)
print(f"{'feature':24s}" + "".join(f"{h[:14]:>16s}" for h in hdr))
print(f"{'n':24s}" + "".join(f"{profiles[h][1]:>16d}" for h in hdr))
for k in FEATS:
    print(f"{k:24s}" + "".join(f"{profiles[h][0][k]:>16.1f}" for h in hdr))

print("\n== B. What changed in leaner answers vs base-plain greedy (problems where the arm is >=2% leaner) ==")
def change_tags(ref, new):
    a, b = feats(ref), feats(new); t = []
    for k in ("vector", "set/map", "sort", "to_string/stringstream", "string building", "nested loop"):
        if a[k] and not b[k]: t.append("dropped " + k)
    for k in ("bit ops", "early exit in loop", "C array", "reserve", "const ref param", "algorithm call"):
        if b[k] and not a[k]: t.append("added " + k)
    la = len(re.findall(r"\b(?:for|while)\s*\(", strip_comments(ref))); lb = len(re.findall(r"\b(?:for|while)\s*\(", strip_comments(new)))
    if lb < la: t.append("fewer loops")
    if lb == 0 and la > 0: t.append("loop -> closed form")
    return t or ["other (same constructs)"]
wins = {}
for a in arms[1:]:
    tags, ratios = Counter(), []
    n = 0
    for p in rows:
        r, g = greedy_prog(p, "base-plain"), greedy_prog(p, a)
        cr, cg = cost(r), cost(g)
        if cr and cg and cg / cr < 0.98:
            n += 1; ratios.append(cg / cr)
            for t in change_tags(codes["base-plain"][p], codes[a][p]): tags[t] += 1
    wins[a] = n
    print(f"\n{a}: {n} leaner answers, median ratio {st.median(ratios):.3f}")
    for t, c in tags.most_common(): print(f"   {t:32s} {c:4d}  ({100*c/n:.0f}%)")

print("\n== C. Closeness to GPT-OSS's own answer (difflib similarity of greedy code, same problem, both pass) ==")
norm = lambda c: re.sub(r"\s+", " ", strip_comments(c)).strip()
for a in ["base-plain", "rl-r3-efficient", "distill-efficient"]:
    sims = []
    for p in rows:
        if passes(greedy_prog(p, a)) and passes(greedy_prog(p, "gptoss120b-efficient")) and codes[a].get(p) and codes["gptoss120b-efficient"].get(p):
            sims.append(difflib.SequenceMatcher(None, norm(codes[a][p]), norm(codes["gptoss120b-efficient"][p])).ratio())
    print(f"{a:24s} n={len(sims)} median similarity {st.median(sims):.3f} mean {st.mean(sims):.3f}")

print("\n== D. On distill's leaner answers: same technique as GPT-OSS? ==")
same_cut = both = 0
for p in rows:
    r, d, g = greedy_prog(p, "base-plain"), greedy_prog(p, "distill-efficient"), greedy_prog(p, "gptoss120b-efficient")
    cr, cd, cg = cost(r), cost(d), cost(g)
    if cr and cd and cd / cr < 0.98:
        if cg:
            both += 1; same_cut += abs(cd - cg) / cg <= 0.05
print(f"distill leaner answers where GPT-OSS greedy is measured: {both}; distill within 5% of GPT-OSS's count: {same_cut}")
