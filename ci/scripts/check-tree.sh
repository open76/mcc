#!/usr/bin/env sh
set -eu
. "$(dirname "$0")/env.sh"

status=0

echo "[tree] checking for empty source/header/script/doc files"
empty=$(find . \
  -path './.git' -prune -o \
  -path './build' -prune -o \
  -path './stage2' -prune -o \
  -path './dist' -prune -o \
  -type f \( -name '*.c' -o -name '*.h' -o -name '*.sh' -o -name '*.md' -o -name 'Makefile' \) -size 0 -print)
if [ -n "$empty" ]; then
  echo "$empty"
  status=1
fi

echo "[tree] checking source/header line limits <= ${MCC_CI_MAX_LINES}"
over=$(find include src lib -type f \( -name '*.c' -o -name '*.h' \) -print | while IFS= read -r f; do
  n=$(wc -l < "$f" | tr -d ' ')
  if [ "$n" -gt "$MCC_CI_MAX_LINES" ]; then
    printf '%s:%s\n' "$f" "$n"
  fi
done)
if [ -n "$over" ]; then
  echo "$over"
  status=1
fi

echo "[tree] checking forbidden generated artifacts in the source tree"
artifacts=$(find . \
  -path './.git' -prune -o \
  -path './build' -prune -o \
  -path './stage2' -prune -o \
  -path './dist' -prune -o \
  -path './libmccrt.a' -prune -o \
  -path './libmcc.a' -prune -o \
  -path './libmcc.so' -prune -o \
  -type f \( -name '*.o' -o -name '*.a' -o -name '*.exe' -o -name '*.s' \) -print)
if [ -n "$artifacts" ]; then
  echo "$artifacts"
  status=1
fi

exit "$status"
