#!/usr/bin/env sh
set -eu
. "$(dirname "$0")/env.sh"

version=$(./mcc --version | awk 'NR==1 {print $2}')
name="MCC-${version}"
mkdir -p dist
rm -rf "dist/$name" "dist/$name.zip"
mkdir -p "dist/$name"

# Copy only source-controlled style payload, never build outputs.
find . -mindepth 1 -maxdepth 1 \
  ! -name '.git' \
  ! -name 'build' \
  ! -name 'stage2' \
  ! -name 'dist' \
  ! -name 'mcc' \
  ! -name 'libmccrt.a' \
  ! -name 'libmcc.a' \
  ! -name 'libmcc.so' \
  ! -name 'tmp*' \
  -exec cp -R {} "dist/$name/" \;

(cd dist && zip -qr "$name.zip" "$name")
sha256sum "dist/$name.zip" > "dist/$name.zip.sha256"
echo "dist/$name.zip"
