# Governance

MCC uses a maintainer-led model under Open76. Technical decisions are made in
public issues and pull requests when possible. The project favors working code,
small reproducible tests and clear architecture over abstract consensus.

## Decision order

1. C language correctness and target ABI correctness.
2. Reproducible tests.
3. Maintainable architecture.
4. Practical performance and output size.
5. Developer convenience.

## Release authority

Open76 maintainers decide when a release is tagged. Release candidates must pass
local CI, hosted CI and stage2 when the changed area can affect self-build.
