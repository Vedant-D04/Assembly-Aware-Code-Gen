Git copies (commit 69c0496) of every project module the best-of-8 CPU steps import, so the run does not
depend on older copies in the NYU checkout. `bestof_pilot.py` is `rewrite_assisted_tools/pilot.py` and
`bestof_map_assembly.py` is `rewrite_assisted_full_tools/map_assembly.py`, renamed so they cannot clash.
Path order in run_bestof.sh: human_rewrite_sft182_tools (frozen verifier used by the calibration) first,
then this folder, then the project root.
