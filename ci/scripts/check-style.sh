#!/usr/bin/env sh
set -eu

status=0
files=$(find . \
  -path './.git' -prune -o \
  -path './build' -prune -o \
  -path './stage2' -prune -o \
  -path './dist' -prune -o \
  -type f \( -name '*.c' -o -name '*.h' -o -name '*.sh' -o -name '*.md' -o -name 'Makefile' \) -print)

echo "[style] checking trailing whitespace"
if grep -n '[[:blank:]]$' $files; then
  status=1
fi

echo "[style] checking tab indentation in C headers/sources"
if find include src lib -type f \( -name '*.c' -o -name '*.h' \) -print | xargs grep -n $'\t'; then
  status=1
fi

exit "$status"
