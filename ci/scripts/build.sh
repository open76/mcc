#!/usr/bin/env sh
set -eu
. "$(dirname "$0")/env.sh"

echo "[build] CC=$CC BUILD_DIR=$BUILD_DIR"
$MAKE clean >/dev/null
$MAKE CFLAGS="$MCC_CI_CFLAGS" all
./mcc --version
