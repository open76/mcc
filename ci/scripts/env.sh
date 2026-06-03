#!/usr/bin/env sh
# Shared CI defaults for MCC local and hosted pipelines.
set -eu

: "${CC:=cc}"
: "${AR:=ar}"
: "${MAKE:=make}"
: "${BUILD_DIR:=build}"
: "${MCC_CI_MAX_LINES:=2000}"
: "${MCC_CI_CFLAGS:=-std=c11 -g -fno-common -Wall -Wno-switch}"

export CC AR MAKE BUILD_DIR MCC_CI_MAX_LINES MCC_CI_CFLAGS
