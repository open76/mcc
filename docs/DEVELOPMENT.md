# MCC Development Guide

Project repository: https://github.com/open76/mcc


MCC is kept intentionally close to the metal: a C11 codebase, POSIX shell tools
and a Makefile. New infrastructure should make compiler work safer, not hide the
compiler behind a second build system.

## Required local loop

```sh
make clean
make
make test
make stage2
make check
```

`make stage2` matters because many regressions only appear when MCC compiles its
own frontend, driver and backend modules.

## Module policy

Create a new file when it owns a real compiler responsibility. Do not split code
only to satisfy a number, and do not keep empty reservation files. A good module
has a stable noun in the architecture: diagnostics rendering, target ABI
classification, driver option parsing, aggregate stores, source mapping, and so
on.

## Line limits

The CI default is 2000 lines for `.c` and `.h` files. That is a guardrail, not an
architecture. Files should normally be much smaller, but the right split is based
on ownership and dependency direction.

## Release hygiene

Generated files stay out of source archives. Release archives are produced by
`ci/scripts/dist.sh`, which copies only the project payload and writes a SHA-256
checksum next to the zip.
