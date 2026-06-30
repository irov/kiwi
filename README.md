# kiwi

Small C reader for Kiwi binary primitives used by local Figma `.fig` canvas decoding.

The library owns only backend-free wire-format primitives:

- byte reader state with assertion-backed bounds invariants;
- unsigned/signed varint reads;
- Kiwi float reads;
- UTF-8 codepoint reads;
- byte-array span reads.

Schema interpretation, file-level validation, diagnostics, and Figma-specific normalized document construction stay in the host SDK.
