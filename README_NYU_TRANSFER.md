# Jackal to NYU Data Transfer

`prepare_nyu_transfer.py` is a standalone Python standard-library tool. It
packages the files needed to bring the prepared cohort and selected references
to NYU, without copying all of CodeNet or installed environments.

## On Jackal

Run from the project root:

```bash
python3 prepare_nyu_transfer.py --dry-run
python3 prepare_nyu_transfer.py
```

The first command checks required files and prints the inventory. The second
writes `transfers/nyu_transfer.tar.gz` and verifies its checksums. It refuses
to overwrite an existing package. If packaging fails partway through, do not
transfer that partial file: retry with a new `--output` filename after resolving
the error. No source dataset files are edited or deleted.

Included:
- Complete prepared index, including statements, splits and test paths.
- Every indexed public/private input and expected-output file.
- The preparation baseline source and minimum-weighted-count human source for
  each relevant problem.
- Fastest and progressively lower-count human sources from the aggregate
  runtime summary, if present. The server summary is preferred over a copied
  snapshot. These are selected references, not a complete candidate pool.
- Preparation/scoring metadata and the weighted summary.
- Available saved Qwen14B result JSON, generated source and responses. These
  can overlap the files already in Git; verified extraction skips identical
  existing files.

Excluded: model weights, Conda environments, full human pools, the accepted
manifest, million-row audit streams and detailed per-candidate timing records.
Fresh full human searches still require those additional files.

## Download to Your Mac

Run in the Mac terminal while connected to Jackal's network/VPN:

```bash
rsync -avz --progress \
  desabh@jackal.luddy.indiana.edu:~/Vedant-projects/efficient_ai_project/transfers/nyu_transfer.tar.gz \
  ~/Downloads/
```

Keep the Jackal archive's printed SHA-256 value. Compare it on your Mac:

```bash
shasum -a 256 ~/Downloads/nyu_transfer.tar.gz
```

## Upload and Extract on NYU

Use OOD/Jupyter's upload interface to upload the archive. No direct SSH access
to NYU is assumed. Confirm the destination folder using the browser and terminal
before extracting. Keep this private dataset package out of Git.

Obtain the same `prepare_nyu_transfer.py` on NYU, then run with actual paths:

```bash
python3 prepare_nyu_transfer.py --verify /path/to/nyu_transfer.tar.gz
python3 prepare_nyu_transfer.py \
  --extract /path/to/nyu_transfer.tar.gz \
  --destination "$HOME/projects/Assembly-Aware-Code-Gen"
```

Extraction verifies archive contents against the embedded manifest, rejects
unsafe paths and symlinks, skips identical existing files and refuses to replace
different existing files. If NYU's checkout differs, extract into a separate
directory and reconcile the inputs deliberately rather than overwriting them.
The archive preserves relative project paths; old absolute server paths inside
historical metadata remain historical references.

Verify a file's authenticity by comparing the archive SHA-256 out of band with
the value recorded on Jackal. The embedded manifest detects corruption but is
not an independent signature.

## What This Does Not Establish

Copying tests does not validate them: known invalid generated tests must still
be fixed before RL rewards are used. Historical Jackal timing/count metadata is
preserved, not relabelled as NYU measurements. Recompile, test and benchmark
selected references under the NYU toolchain before comparing new candidates.
Dataset and human source material retain their upstream terms; the transfer
package is for the private research workspace, not public redistribution.
