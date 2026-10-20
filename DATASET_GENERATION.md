# CodeNet Data Preparation and Extraction

This document outlines the pipeline used to extract and prepare our dataset of 747 high-quality C++ problems from the Project_CodeNet dataset.

## Objective
The goal was to construct a robust dataset of algorithmic programming problems containing clean C++ source solutions, reliable problem statements, and validated tests for a compiler optimization / opcode density task.

## Pipeline Steps (`step1_data_prep.py`)

1. **Initial Filtering:**
   - Scanned the full `Project_CodeNet` dataset.
   - Kept problems with English problem descriptions, valid inputs and outputs, and at least a few accepted C++ solutions.
   - Filtered out problems that expect floating-point output values (ensuring discrete output logic).

2. **Validation and Compilation:**
   - Evaluated candidate C++ solutions by compiling them natively and testing them against the dataset's public input/output tests.
   - For this run, the pipeline was run using the **Apple Clang** toolchain natively on macOS (with the `--allow-any-toolchain` bypass).

3. **Fuzzing and Consensus Testing:**
   - To ensure robustness, we ran a consensus-fuzzing pass.
   - Generated 19 mutated input tests (4 public variations, 15 private variations) for each problem.
   - Accepted problems only if all compiled C++ solutions agreed on the exact output for the mutated inputs.

4. **Token & Instruction Constraints:**
   - Solutions were tokenized with the Qwen tokenizer (`Qwen/Qwen2.5-Coder-1.5B`).
   - Strict size constraints were applied to the C++ solutions: between `50` and `350` tokens.
   - Assembly instruction counts (OpCode density) were recorded for each candidate.

5. **Final Output Compilation:**
   - Extracted prompt metadata, base asm counts, and paths to fuzzed test files.
   - Formatted the final dataset into `data/data_prep_index.jsonl`.
   
## Final Dataset Statistics
- **Total Validated Problems:** 747 (exhausted from the entire CodeNet pool of ~2,382 candidates passing cheap filters)
- **Train Split:** 647
- **Evaluation Split:** 100
- **Format:** JSON lines (`.jsonl`)

The resulting data directory contains the finalized index, execution metadata, and partial logs from the extraction process.
