# MCC Architecture

MCC is organized around real implementation boundaries. Directories are kept only
when they contain code that is already part of the compiler.

## Driver

`src/driver` owns command-line help, version output, option parsing, warning
policy flags, compilation phases, temporary files, assembler invocation, linker
invocation and output mode selection. It is split into state, option parsing, cc1,
filesystem/path helpers, subprocess/linker orchestration and the public driver
entry point. Its supported option surface is large enough to build MCC itself
through `make stage2`.

## Frontend

`src/frontend` owns tokenization, parser support, type parsing, initializer
parsing, statement parsing, expression parsing, top-level declarations, AST
construction, type construction/checking and constant expression evaluation.

The parser is intentionally split by responsibility instead of being one giant
translation unit:

- `parser_support.c`: parser state, scopes, node/object constructors
- `parser_types.c`: declaration specifiers, declarators and type names
- `parser_init.c`: local/global initializers and relocation data
- `parser_stmt.c`: statements and compound blocks
- `parser_eval.c`: constant expression evaluation and assignment lowering
- `parser_expr.c`: binary, conditional, assignment and cast expressions
- `parser_unary.c`: unary/postfix expressions, calls, structs and unions
- `parser_toplevel.c`: functions, globals and translation-unit parsing

## Diagnostics

`src/diagnostics` owns diagnostic state, color policy, message formatting, source
line extraction, caret rendering and warning-group state. The lexer now only
lexes source; it no longer owns MCC's diagnostic renderer.

## Preprocessor

`src/preprocessor` owns preprocessing, macro expansion and include resolution.

## Backend

`src/backend` owns direct AST-to-x86_64 assembly generation. The backend is now split into core emission state, address/load/store lowering, casts, call/ABI helpers, expression lowering, statement lowering and translation-unit emission. Call-site stack alignment, struct-return paths, varargs register save areas and the current atomic builtin lowering are covered by regression tests. A separate IR layer is intentionally absent until MCC has a real IR design and implementation.

## Support

`src/support` owns reusable containers, formatting, string arrays, hashmap internals and Unicode support. Hashmap probing/rehashing, public map operations and tests are separate modules instead of one kitchen-sink support file.

## Runtime

`lib/compiler-rt` contains only runtime helpers that exist today. Future runtime
helpers should be added when implemented, not as empty boundary files.
