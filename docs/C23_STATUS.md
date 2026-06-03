# MCC C23 Status

MCC 1.0.0 includes the initial C23-facing frontend surface implemented during
the 0.x development series. This document tracks support honestly: implemented
features have tests, partial features are marked as partial and larger semantic
work remains explicit.

| Feature | Status |
| --- | --- |
| Digit separators, e.g. `1'000'000` | Implemented |
| `_BitInt(N)` | Implemented for widths up to 64 bits |
| `[[nodiscard]]` | Implemented |
| `[[maybe_unused]]` | Implemented |
| `static_assert(expr)` / `_Static_assert(...)` | Implemented |
| Labels before declarations | Implemented |
| Labels at end of block | Implemented |
| `char8_t` | Implemented |
| UTF-8 character literal `u8'a'` | Implemented |
| Fixed underlying enum type, e.g. `enum E : unsigned char` | Implemented |
| `constexpr` object specifier | Accepted for constant-initialized objects |
| Full C23 library surface | Planned |
| Complete `_BitInt` arbitrary precision lowering | Planned |
