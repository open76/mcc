#!/usr/bin/env sh
set -eu
. "$(dirname "$0")/env.sh"

echo "[test] running compiler test suite"
$MAKE test
