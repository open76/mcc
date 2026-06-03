#!/usr/bin/env sh
set -eu
. "$(dirname "$0")/env.sh"

echo "[stage2] building MCC with MCC"
$MAKE stage2
stage2/mcc --version
