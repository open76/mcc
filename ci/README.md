# MCC CI

This directory contains the same checks used by maintainers before publishing a
release archive. The scripts are intentionally plain POSIX shell so they can run
on a minimal Linux machine without Python, CMake or vendor-specific CI helpers.

## Pipeline

```text
check-tree   verifies repository hygiene, line limits and generated artifacts
check-style  rejects trailing whitespace and tab indentation in C files
build        builds mcc and libmcc.a/libmcc.so with the host compiler
test         runs the MCC compiler test suite
stage2       rebuilds MCC using the freshly built ./mcc
smoke-cli    validates user-facing driver commands
dist         creates a release zip and sha256 checksum
```

Run everything locally:

```sh
ci/scripts/all.sh
```

These checks are not cosmetic. They prevent common compiler-project failures:
shipping object files, silently growing godfiles, breaking stage2, or publishing
a driver that passes tests only through Makefile assumptions.
