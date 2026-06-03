# Contributions

Thank you for helping MCC. This project is a compiler, so correctness,
reproducibility and maintainability matter more than rushed features.

Repository: https://github.com/open76/mcc

## Contribution rules

- Keep changes real: no placeholder files, fake implementations or decorative
  modules.
- Add files when architecture needs them. Do not force code into a fixed number
  of files.
- Keep modules focused and avoid godfiles. CI currently enforces size and tree
  hygiene checks.
- Prefer small, testable changes over huge rewrites.
- Update docs and roadmap entries when behavior changes.
- Add regression tests for parser, preprocessor, diagnostics, driver and codegen
  behavior.

## Build before opening a pull request

```sh
make
make test
make check
make smoke
```

For backend, driver, runtime or preprocessor changes, also run:

```sh
make stage2
make ci
```

## Patch expectations

Every non-trivial compiler patch should explain:

1. what behavior changes;
2. why the previous behavior was wrong or insufficient;
3. which tests prove the new behavior;
4. whether the change affects generated assembly, ABI, diagnostics or runtime
   linking.

## Coding style

- C11 source unless a file documents a stricter reason.
- No `.inc` files for implementation sharing.
- No hidden generated source checked into the repo.
- Prefer explicit names over clever abbreviations.
- Comments should explain compiler reasoning, invariants and ABI rules, not
  restate obvious C syntax.

## Licensing

By submitting a contribution, you agree that it is licensed under the Apache
License, Version 2.0, with Open76 as project licensor. Do not submit code you do
not have the right to contribute.
