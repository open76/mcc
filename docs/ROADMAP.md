# MCC Roadmap

## C23 frontend

- [x] Digit separator in numeric literals: `1'000'000`
- [x] `[[nodiscard]]`
- [x] `[[maybe_unused]]`
- [x] `static_assert(expr)` and `_Static_assert(...)`
- [x] `_BitInt(N)` for widths up to 64 bits
- [x] `char8_t`
- [x] `u8'a'`
- [x] Fixed underlying enum types, e.g. `enum E : unsigned char`
- [x] C23 `constexpr` object specifier accepted for constant-initialized objects

## Diagnostics

- [x] Dedicated MCC diagnostics subsystem, no lexer-owned renderer
- [x] Colored errors
- [x] Warning groups and Werror policy (`-w`, `-Wall`, `-Wextra`, `-Werror`, `-Wno-*`)
- [x] Notes and help messages
- [x] Source-line rendering with gutter and file:line:column information
- [x] Improved caret rendering
- [x] `-Wall` accepted by the real driver
- [x] `-Wextra` accepted by the real driver
- [x] `-Werror` implemented for current warnings
- [x] `-Wunused` implemented for local variables
- [x] `-Wreturn-type` implemented for conservative missing-return checks
- [x] `-Wimplicit-function-declaration` implemented
- [x] Multi-line diagnostic ranges
- [ ] Fix-it hints for selected diagnostics
- [x] Macro expansion diagnostic backtraces

## Refactor and repository hygiene

- [x] Removed empty boundary translation units
- [x] Removed the unused `src/ir` directory
- [x] Split the monolithic parser into focused frontend modules
- [x] Split diagnostics into focused modules
- [x] Kept source files below 2k lines in this milestone
- [x] Replaced empty CLI module with real help/version/option handling
- [x] Split backend codegen godfile into focused modules
- [x] Split driver orchestration into state/options/cc1/files/subprocess modules
- [x] Split support hashmap and string helpers into focused modules

## Driver

- [x] `mcc file.c`
- [x] `mcc -c file.c`
- [x] `mcc -S file.c`
- [x] `mcc -E file.c`
- [x] `mcc -o out file.c`
- [x] `mcc file.o lib.a`
- [x] `-I`
- [x] `-D`
- [x] `-U`
- [x] `-L`
- [x] `-l`
- [x] `-std=c11/c17/c23` validated by the driver
- [x] `-O0/-O1/-O2` validated by the driver; 0.1.1 adds a conservative backend/assembly optimization pass
- [x] `-g` controls debug line emission; default builds avoid `.loc` debug-line bloat
- [x] `-Wall/-Wextra`, `-Wno-*`, `-w`, `-Werror`, `-Wno-error`, `-pedantic` handled by the real driver

## Self-build

- [x] MCC can compile all MCC project C sources through `make stage2`
- [x] Build-compatible handling for `-Wno-switch`, `-fno-common`, `-std=c11`, `-g`, `-Wall`
- [x] Stage-2 output is isolated under `stage2/`

## Runtime

- [x] `libmcc.a/libmcc.so`
- [x] `memcpy`, `memset`, `memcmp` runtime fallbacks with MCC-prefixed helpers and public fallback symbols
- [x] 128-bit division/modulo helpers
- [x] `_BitInt` helpers
- [ ] Future stack protector support (`-fstack-protector` policy and guard lowering)
- [x] Initial builtins
- [ ] Future minimal startup support (`crt1`/entry policy)

## Builtins and GNU compatibility

- [x] `__builtin_va_start` exposed through MCC stdarg support and tested
- [x] `__builtin_va_arg` exposed through MCC stdarg support and tested
- [x] Parser-native `__builtin_va_start` expression without stdarg macro lowering
- [x] Parser-native `__builtin_va_arg` expression without stdarg macro lowering
- [x] `__builtin_expect`
- [x] `__builtin_unreachable`
- [x] `__builtin_trap`
- [x] `__builtin_memcpy`
- [x] `__builtin_memset`
- [x] Better `__attribute__((...))` groundwork for packed/aligned and standard attributes
- [x] GNU inline assembly accepts qualifiers, operand sections and clobber sections for template-only lowering
- [ ] Full GNU inline asm operand constraint lowering

## Backend and target

- [x] Split backend emission into address/load/store, cast, call, expr, stmt and unit modules
- [ ] Fully split ABI classification from code generation
- [ ] Split assembly emitter into a target-neutral emitter API
- [x] Register `x86_64_sysv` target
- [x] Prepare Linux target layer
- [x] Robust call-site stack alignment tested
- [x] Struct returns by value tested for small and large aggregates
- [x] Varargs tested for GP registers, FP registers and stack overflow arguments
- [x] Atomic compare/exchange builtins smoke-tested
- [x] 0.0.6 peephole-style assembly quality pass: zero materialization via xor, unsigned 32-bit load zero-extension, no empty stack subtraction, chunked aggregate stores
- [ ] Complete atomic memory-order semantics

## Infrastructure and release engineering

- [x] Added `ci/` with real local CI scripts for tree hygiene, style, build, tests, stage2, CLI smoke and dist packaging
- [x] Added hosted CI entry point under `.github/workflows/ci.yml`
- [x] Added `make check`, `make smoke`, `make ci` and `make dist`
- [x] Added repository formatting contracts via `.editorconfig` and `.clang-format`
- [x] Added development, testing, release and infrastructure documentation
- [x] Added release archive generation with SHA-256 checksum
- [x] Added CI guardrails against empty source files, generated artifacts and source/header godfiles above the configured line limit


## 0.0.8 completion pass

- [x] Added C23 `_BitInt(N)` for widths up to 64 bits with proper sizing/sign handling.
- [x] Added `char8_t` and `u8` character literal support.
- [x] Added fixed underlying enum parsing and layout.
- [x] Added label-before-declaration and label-at-end-of-block parsing.
- [x] Added parser-native `__builtin_va_start` and `__builtin_va_arg` lowering.
- [x] Added `__builtin_expect` parsing.
- [x] Added `src/target/` registry with `x86_64_sysv` and a Linux host target layer.
- [x] Added runtime `__divti3`, `__modti3`, `__udivti3`, `__umodti3` and MCC `_BitInt` helper routines to `libmcc.a/libmcc.so`.
- [x] Added tests covering the 0.0.8 frontend/runtime/target additions.


## 0.1.1 backend optimization pass

- [x] Added `src/backend/asm_optimizer.c` as a real assembly cleanup pass, not an `.inc` hack.
- [x] Removed default `.loc` emission; debug locations are emitted only under `-g`.
- [x] Kept `.file` source identity for assembler/test compatibility without forcing line tables.
- [x] Fixed empty function parameter lists so simple definitions are not treated as variadic.
- [x] Avoided SysV varargs register-save area emission for non-variadic functions.
- [x] Made `alloca` bookkeeping lazy so functions that do not use alloca/VLA avoid the alloca-bottom stack slot and prologue store.
- [x] Avoided emitting unused compiler-generated `__func__`/`__FUNCTION__` string data.
- [x] Added tiny leaf-function emission for simple constant returns such as `int main(){return 0;}`.
- [x] Added safe peephole cleanups for redundant jumps-to-next-label, zero moves, no-op stack arithmetic, self moves and frame epilogues.
- [x] Added tests proving tiny default MCC binaries are smaller than GCC default output in the simple `main` case.


## 0.1.1 backend size cleanup

- [x] Made MCC stdarg helper functions `static inline` so they are not emitted unless referenced.
- [x] Kept parser-native `__builtin_va_arg` lowering independent from stdarg helper function emission.
- [x] Added direct call emission for known function symbols.
- [x] Emits `call local_function` for functions defined in the same translation unit or static functions.
- [x] Emits `call external@PLT` for known external function declarations such as `printf`.
- [x] Added a fast register-call path for safe scalar calls without stack arguments.
- [x] Avoided push/pop roundtrips for simple scalar arguments in that fast path.
- [x] Added peephole rewrite for `lea symbol(%rip), %rax` followed by `mov %rax, %argreg` into direct `lea symbol(%rip), %argreg`.
- [x] Added tests ensuring printf-only programs do not emit `__mcc_va_arg_*` helpers.
- [x] Added tests ensuring known calls use direct `call`/`@PLT` instead of `%r10` indirect calls.

## 0.1.2 builtin and source-comment cleanup

- [x] Split frontend builtins into declaration, registry, varargs, atomic and miscellaneous parser modules.
- [x] Added `include/mcc/builtins.h` as the builtin subsystem interface.
- [x] Removed stale inherited links/comments from active MCC source files and rewrote useful notes in MCC terminology.
- [x] Updated README and smoke checks for MCC 0.1.2.


## 0.1.3 preprocessor modularization

- [x] Split the preprocessor into focused modules instead of a single expansion godfile.
- [x] Moved predefined macros such as `__VERSION__` into `src/preprocessor/pp_predefined.c`.
- [x] Isolated macro definition, macro expansion, hidesets, conditional inclusion, includes and string-literal concatenation.
- [x] Kept the public preprocessor API stable through `include/mcc/common.h`.


## 1.0.0 GitHub release readiness

- [x] Moved primary project license to Apache License, Version 2.0 under Open76.
- [x] Added `NOTICE` for repository licensing metadata.
- [x] Added `CODE_OF_CONDUCT.md`, `CONTRIBUTIONS.md`, `CONTRIBUTING.md`, `SECURITY.md`, `SUPPORT.md`, `GOVERNANCE.md`, `MAINTAINERS.md`, `AUTHORS.md` and `CHANGELOG.md`.
- [x] Added GitHub issue templates, pull request template, CODEOWNERS and Dependabot configuration.
- [x] Updated public project links to `https://github.com/open76/mcc`.
- [x] Updated driver version to `1.0.0`.
