# Kainnaattu — Latent Fingerprint Matching

Research prototype for ranking candidate fingerprints from a single latent impression or an examiner-supervised group of partial impressions. Results are investigative leads for human review, not identification decisions.

## Current stage

**Stage 2 — synthetic geometry fixtures.** The repository now has deterministic test fixtures for known rigid rotation and translation, plus controlled missing and false minutiae. The matcher itself is not implemented yet.

## What this commit adds

- A C++17 matcher area for MCC descriptors, descriptor-based Hough alignment, and tests.
- Separate areas for optional Python model adapters, the examiner application, benchmarks, scripts, documentation, and synthetic examples.
- A `data/` location with instructions to keep restricted fingerprint data out of Git.
- Ignore rules for datasets, build output, local environments, and credentials.
- A CMake build and test target for the C++ core.
- Validated data contracts for image metadata, minutiae, impressions, search options, and candidate evidence.
- Synthetic contract tests that reject malformed dimensions, resolution, identity, and quality values.
- Deterministic synthetic minutiae fixtures for known rigid transforms, missing minutiae, and false minutiae.
- An independent right-angle known-answer check for the fixture transform.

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

The contract and geometry tests pass locally with the available compiler. CMake is declared as the reproducible build path but is not installed on this machine yet; the direct verification commands used for this commit were:

```bash
clang++ -std=c++17 -Wall -Wextra -Wpedantic -Icore/include \
  core/tests/types_tests.cpp -o /private/tmp/kainnaattu-types-tests
/private/tmp/kainnaattu-types-tests

clang++ -std=c++17 -Wall -Wextra -Wpedantic -Icore/include \
  core/tests/synthetic_fixtures_tests.cpp -o /private/tmp/kainnaattu-synthetic-tests
/private/tmp/kainnaattu-synthetic-tests
```

Each future development commit will update this file with the new capability, its test command and result, the current stage, and the next planned step.

## Data and use boundaries

Do not commit real fingerprint images, biometric templates, dataset extracts, credentials, or results that expose restricted data. NIST SD301/SD302 access and redistribution terms must be respected. Keep originals and all processing steps traceable when the examiner application is implemented.
