# Security Policy

MCC is a compiler and toolchain component. Security-sensitive bugs include
miscompilations that remove checks, incorrect code generation for memory safety
patterns, unsafe runtime helper behavior and build-system issues that execute
untrusted input unexpectedly.

## Supported versions

The `main` branch and the latest tagged release are supported. Older development
zips are not security-supported.

## Reporting a vulnerability

Open a private GitHub security advisory for `https://github.com/open76/mcc` when
possible. If that is unavailable, contact the maintainers listed in
`MAINTAINERS.md`.

Include:

- MCC version or commit;
- host OS and compiler used to build MCC;
- minimized source file;
- exact command line;
- expected behavior and actual behavior;
- whether the issue affects generated code, diagnostics, driver execution or
  runtime linking.

Please avoid publishing a working exploit before maintainers have had time to
triage and prepare a fix.
