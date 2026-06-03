#!/usr/bin/env sh
set -eu

ci/scripts/check-tree.sh
ci/scripts/check-style.sh
ci/scripts/build.sh
ci/scripts/test.sh
ci/scripts/stage2.sh
ci/scripts/smoke-cli.sh
ci/scripts/dist.sh
