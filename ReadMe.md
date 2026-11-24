# Kainnaattu — Latent Fingerprint Matching

Research prototype for ranking candidate fingerprints from a single latent impression or an examiner-supervised group of partial impressions. Results are investigative leads for human review, not identification decisions.

## Current stage

**Stage 0 — repository scaffold.** This initial commit establishes the project layout and Git hygiene. No matcher, application, dataset, benchmark, or test is implemented yet.

## What this commit adds

- A C++17 matcher area for MCC descriptors, descriptor-based Hough alignment, and tests.
- Separate areas for optional Python model adapters, the examiner application, benchmarks, scripts, documentation, and synthetic examples.
- A `data/` location with instructions to keep restricted fingerprint data out of Git.
- Ignore rules for datasets, build output, local environments, and credentials.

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

There is no runnable code at Stage 0. The first implementation chunk will add a reproducible build and versioned fingerprint/search data contracts. Each future development commit will update this file with the new capability, its test command and result, the current stage, and the next planned step.

## Data and use boundaries

Do not commit real fingerprint images, biometric templates, dataset extracts, credentials, or results that expose restricted data. NIST SD301/SD302 access and redistribution terms must be respected. Keep originals and all processing steps traceable when the examiner application is implemented.
