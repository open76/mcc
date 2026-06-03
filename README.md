# MCC: Modern C Compiler

[![CI](https://github.com/open76/mcc/actions/workflows/ci.yml/badge.svg)](https://github.com/open76/mcc/actions/workflows/ci.yml)
[![License](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)

MCC is Open76's Modern C Compiler: a compact, self-hosting-oriented C compiler
for x86_64 SysV Linux. The repository is maintained as a serious compiler
project with a real driver, diagnostics layer, preprocessor, frontend, backend,
target layer, runtime library and CI infrastructure.

Repository: https://github.com/open76/mcc

## Status

MCC `1.0.0` is the first GitHub-ready release line. It keeps the previous
compiler functionality and focuses on project maturity: Apache-2.0 licensing
under Open76, complete contribution documents, security policy, issue templates,
release process, CI checks and maintainable repository metadata.

## Build

```sh
make
```

This builds:

- `mcc`: the compiler driver.
- `libmcc.a`: the static MCC compiler runtime.
- `libmcc.so`: the shared MCC compiler runtime.

## Test

```sh
make test
make check
make smoke
```

Full local CI:

```sh
make ci
```

Stage2 self-build:

```sh
make stage2
```

## Install layout

```sh
sudo make install
```

By default this installs the driver to `/usr/bin/mcc` and MCC resources to:

```text
/usr/lib/x86_64-linux-mcc/
  include/
  libmcc.a
  libmcc.so
  mccrt.h
```

The driver also accepts `--resource-dir <dir>` and `MCC_RESOURCE_DIR=<dir>` for
development or non-system toolchain layouts.

At link time, MCC scans generated objects for MCC runtime references. If no
`__mcc_*`/`mccrt_*` helper is referenced, it does not add `-lmcc`. If a helper is
needed, normal dynamic links use `libmcc.so`; `-static` uses `libmcc.a`.

## Driver examples

```sh
./mcc file.c
./mcc -c file.c
./mcc -S file.c
./mcc -E file.c
./mcc -o out file.c
./mcc -I include -DNAME=1 -UOLD -std=c11 file.c
```

## Repository map

```text
include/mcc/       public MCC headers
src/driver/        command-line driver and subprocess orchestration
src/frontend/      lexer, parser, type system, semantic helpers and builtins
src/preprocessor/  directives, macros, hidesets, includes and predefined macros
src/backend/       x86_64 SysV code generation and assembly output
src/target/        target registry, ABI and object/runtime integration
src/diagnostics/   source ranges, colors, notes, help and rendered diagnostics
src/support/       reusable containers and formatting helpers
lib/include/       MCC freestanding/system header overlay
lib/compiler-rt/   runtime helpers linked on demand through libmcc
ci/                local and hosted CI scripts/configuration
docs/              architecture, testing, release and development docs
```

## Contributing

Read [CONTRIBUTIONS.md](CONTRIBUTIONS.md), [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md)
and [SECURITY.md](SECURITY.md) before opening issues or pull requests.

## License

MCC is distributed by Open76 under the Apache License, Version 2.0. See
[LICENSE](LICENSE) and [NOTICE](NOTICE).
