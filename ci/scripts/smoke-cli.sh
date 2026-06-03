#!/usr/bin/env sh
set -eu

echo "[cli] checking basic user-facing commands"
./mcc --help >/tmp/mcc-help.txt
grep -q 'mcc \[options\] file' /tmp/mcc-help.txt
grep -q -- '-std=c11' /tmp/mcc-help.txt
./mcc --version | grep -q 'MCC 1.0.0'

tmp=${TMPDIR:-/tmp}/mcc-smoke-$$
mkdir -p "$tmp"
cat > "$tmp/main.c" <<'SRC'
int main(void) { return 0; }
SRC
./mcc -c -o "$tmp/main.o" "$tmp/main.c"
./mcc -S -o "$tmp/main.s" "$tmp/main.c"
./mcc -E "$tmp/main.c" >/tmp/mcc-preprocessed.c
test -s "$tmp/main.o"
test -s "$tmp/main.s"
rm -rf "$tmp" /tmp/mcc-help.txt /tmp/mcc-preprocessed.c
