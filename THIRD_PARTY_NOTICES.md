# Third-Party Resources and Acknowledgements

These notices identify external research resources. They do not transfer
ownership of this project's original contributions and do not make the private
repository public or open source. Model weights, installed libraries and the
original CodeNet corpus are not bundled here.

## Qwen Models

The primary evaluation uses the Qwen team's
[Qwen2.5-Coder-14B-Instruct](https://huggingface.co/Qwen/Qwen2.5-Coder-14B-Instruct),
whose model card identifies Apache-2.0 licensing and links to its
[license text](https://huggingface.co/Qwen/Qwen2.5-Coder-14B-Instruct/blob/main/LICENSE).
Earlier trials used the
[7B-Instruct base](https://huggingface.co/Qwen/Qwen2.5-Coder-7B-Instruct) and
[32B-Instruct](https://huggingface.co/Qwen/Qwen2.5-Coder-32B-Instruct).
The planned training target is
[Qwen2.5-Coder-1.5B](https://huggingface.co/Qwen/Qwen2.5-Coder-1.5B), not a
completed training result. Consult each exact checkpoint's license before
redistributing weights or derivatives; preserve applicable notices and mark
modifications where required. Quantised inference does not replace upstream
licensing terms.

Research reference: Hui et al., *Qwen2.5-Coder Technical Report* (2024),
[arXiv:2409.12186](https://arxiv.org/abs/2409.12186).

## CodeNet-Tuned 7B Adapter

Earlier experiments used felixwangg's
[Qwen2.5-Coder-7B-func-stage1-4k](https://huggingface.co/felixwangg/Qwen2.5-Coder-7B-func-stage1-4k)
LoRA adapter with the official Qwen7B-Instruct base. Its experiment README
records the model-card license tag and training-data provenance available at
the time. The associated
[CodeNet C/C++ dataset](https://huggingface.co/datasets/felixwangg/codenet-c-cpp-stage1-4k)
has separate provenance; do not infer dataset redistribution permission from
the adapter license. No adapter weights or training dataset are included.

## NVIDIA Trial

An earlier trial used
[NVIDIA OpenCodeReasoning-Nemotron-14B](https://huggingface.co/nvidia/OpenCodeReasoning-Nemotron-14B).
Consult that repository's model card, license and base-model notices for its
terms. The local trial README records the attribution used for the experiment.
No NVIDIA weights or training data are redistributed here.

## Project CodeNet and Original Programming Content

Human submissions, problem identifiers and native sample inputs used by the
experiments originate from
[IBM Project CodeNet](https://github.com/IBM/Project_CodeNet), which aggregates
content from AIZU Online Judge and AtCoder. Consult the
[upstream repository license](https://github.com/IBM/Project_CodeNet/blob/main/LICENSE),
the terms accompanying the exact downloaded dataset, and applicable source
content terms. The repository license alone is not a blanket rights grant
over every third-party statement or human submission.

Research reference: Puri et al., *Project CodeNet: A Large-Scale AI for Code
Dataset for Learning a Diversity of Coding Tasks* (2021),
[arXiv:2105.12655](https://arxiv.org/abs/2105.12655).

The CodeNet directory, original problem-statement prompts and large preparation
indexes are excluded from Git. Result files retain problem/submission IDs and
derived numerical measurements for attribution and traceability. Generated
solution sources and raw responses are experiment artifacts, not a guarantee
that model output is original or free of third-party material. Review them
before any broader redistribution.

## Software Dependencies

The experiments use external software including GCC, Python, PyTorch,
Transformers, PEFT, Accelerate, Datasets, bitsandbytes, NumPy and Matplotlib.
These are obtained separately and retain their upstream licenses. Dependency
files and saved environment metadata identify the software used; this
repository does not relicense or bundle their distributions.

## Citations Versus Licensing

Citations acknowledge research contributions; they do not substitute for
license compliance. If a later release includes third-party weights, source
code, data or modified upstream material, include the applicable full license
texts and notices and comply with their terms. The original project currently
has no open-source license grant; see LICENSE.md.
