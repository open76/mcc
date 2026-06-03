# MCC Testing

MCC tests are organized by language surface and compiler subsystem.

- `tests/c11`: executable C11 behavior tests inherited and maintained for MCC.
- `tests/c23`: C23-specific frontend and semantics tests.
- `tests/gnu`: GNU C extensions accepted by MCC.
- `tests/driver`: command-line, preprocessing, object and link-driver tests.
- `tests/diagnostics`: negative tests for warning/error rendering.
- `tests/regression`: bugs that must never come back.

The main entry point is:

```sh
make test
```

For release confidence, run:

```sh
ci/scripts/all.sh
```

That includes tree hygiene, style checks, normal tests, stage2 and CLI smoke
coverage.
