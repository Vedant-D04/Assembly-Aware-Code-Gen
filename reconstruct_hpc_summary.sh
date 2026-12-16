#!/bin/bash
# HPC Smoke Test Reconstruction Command
# Run this on the HPC system where the smoke test was executed
# This is CPU-only and does not require GPU, model loading, or file modification

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

echo "=========================================="
echo "HPC Smoke Test Summary Reconstruction"
echo "=========================================="
echo ""

# Reconstruct corrected summary from iteration records
# This reads existing saved iteration data and applies fixed token accounting logic
python3 step3_qwen15b_iterative.py reconstruct \
  --output data/qwen15b_iterative \
  --baseline data/qwen15b_prompting/standard

echo ""
echo "=========================================="
echo "Reconstruction Complete"
echo "=========================================="
echo ""
echo "Corrected summary written to:"
echo "  data/qwen15b_iterative/summary_corrected.json"
echo ""
echo "Original files preserved:"
echo "  data/qwen15b_iterative/summary.json (old - with bugs)"
echo "  data/qwen15b_iterative/run_meta.json (unchanged)"
echo "  data/qwen15b_iterative/final.json (unchanged)"
echo "  data/qwen15b_iterative/problems/*/iteration_*/result.json (unchanged)"
echo ""
