"""GPU-free checks for the human-agreement test builder."""
import random
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent / "difftest_tools"))
import difftest  # noqa: E402


def test_same_output_whitespace_and_floats():
    assert difftest.same_output("1 2\n3  \n\n", "1 2\n3")
    assert difftest.same_output("0.3333333333\n", "0.33333333")
    assert not difftest.same_output("0.34\n", "0.33\n")
    assert not difftest.same_output("Yes\n", "No\n")
    assert not difftest.same_output("1 2\n", "1 2 3\n")


def test_mutation_is_deterministic_and_keeps_line_count():
    examples = ["3\n1 2 3\n", "4\n5 6 7 8\n"]
    a = difftest.candidate_inputs(examples, 30, random.Random("42:p00001"))
    b = difftest.candidate_inputs(examples, 30, random.Random("42:p00001"))
    assert a == b and a
    assert all(len(text.splitlines()) == 2 for text in a)
    assert not set(map(difftest.normalise, a)) & set(map(difftest.normalise, examples))


def test_count_tokens_are_protected():
    lines = ["3", "1 2 3"]
    assert 3 in difftest.structural_values(lines, 0)
    for text in difftest.candidate_inputs(["3\n1 2 3\n"], 40, random.Random(1)):
        assert text.splitlines()[0] == "3"


def test_separators_survive_and_comma_numbers_mutate():
    out = difftest.candidate_inputs(["2,4\n3,5\n"], 20, random.Random(7))
    assert out and all(line.count(",") == 1 for text in out for line in text.splitlines())


def test_problem_id_from_paths():
    assert difftest.problem_id_from("trained/p03131/sample-2/solution.cpp") == "p03131"
    assert difftest.problem_id_from("p02258.cpp") == "p02258"
    assert difftest.problem_id_from("misc/solution.cpp") is None
