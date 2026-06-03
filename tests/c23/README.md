# C23 Tests

This directory is for tests that depend on C23 behavior rather than generic C11
semantics. Digit separators and C23 `static_assert` coverage currently run from
`tools/run-tests.sh`; future file-based tests should live here when they become
large enough to maintain independently.
