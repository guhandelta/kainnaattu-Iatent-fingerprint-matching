# V1 data contracts

The C++ core currently uses small, dependency-free structures for image metadata,
minutiae, impressions, search options, and candidate evidence. They are intentionally
independent of image codecs, neural-network runtimes, and user-interface code.

Validation rejects missing image identity, zero dimensions, non-positive resolution,
and minutia quality outside `[0, 1]`. Serialization and file-backed gallery formats
will be added after the synthetic geometry fixtures are in place.
