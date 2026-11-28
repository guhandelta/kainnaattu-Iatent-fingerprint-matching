# Kainnaattu — Latent Fingerprint Matching

Research prototype for ranking candidate fingerprints from a single latent impression or an examiner-supervised group of partial impressions. Results are investigative leads for human review, not identification decisions.

## Current stage

**Stage 1 — core build and data contracts.** The repository now has a reproducible C++17/CMake test target and the first dependency-free types for images, impressions, minutiae, search options, and candidate evidence. Matching is not implemented yet.

## What this commit adds

- A C++17 matcher area for MCC descriptors, descriptor-based Hough alignment, and tests.
- Separate areas for optional Python model adapters, the examiner application, benchmarks, scripts, documentation, and synthetic examples.
- A `data/` location with instructions to keep restricted fingerprint data out of Git.
- Ignore rules for datasets, build output, local environments, and credentials.
- A CMake build and test target for the C++ core.
- Validated data contracts for image metadata, minutiae, impressions, search options, and candidate evidence.
- Synthetic contract tests that reject malformed dimensions, resolution, identity, and quality values.

## Project layout

| Path | Planned purpose |
| --- | --- |
| `core/include/latent_matcher/` | Public C++ matcher headers |
| `core/src/` | Matcher implementation |
| `core/tests/` | Matcher tests and synthetic geometry fixtures |
| `adapters/python/` | Optional enhancement, extraction, and retrieval adapters |
| `app/` | Examiner-facing application |
| `benchmarks/` | Reproducible comparisons and result generation |
| `data/` | Local datasets and manifests; data files are ignored |
| `docs/` | Design decisions, evaluation protocol, and limitations |
| `examples/synthetic/` | Shareable synthetic demonstration inputs |
| `scripts/` | Development and validation commands |

## Development and verification

Build and test this stage with:

```bash
cmake -S . -B build -DKAINNAATTU_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

The contract tests pass locally with the available compiler. CMake is declared as the reproducible build path but is not installed on this machine yet; the direct verification command used for this commit was:

```bash
clang++ -std=c++17 -Wall -Wextra -Wpedantic -Icore/include \
  core/tests/types_tests.cpp -o /private/tmp/kainnaattu-types-tests
/private/tmp/kainnaattu-types-tests
```

Each future development commit will update this file with the new capability, its test command and result, the current stage, and the next planned step.

## Data and use boundaries

Do not commit real fingerprint images, biometric templates, dataset extracts, credentials, or results that expose restricted data. NIST SD301/SD302 access and redistribution terms must be respected. Keep originals and all processing steps traceable when the examiner application is implemented.
