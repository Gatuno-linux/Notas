#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")"
export PKGDEST="$PWD"
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
version=$(sed -n 's/^pkgver=//p' PKGBUILD)
archive="notas-$version.tar.gz"
tar --exclude=__pycache__ --transform='s,^,notas/,' -czf "$tmp/$archive" desktop ui scripts tests LICENSE
hash=$(sha256sum "$tmp/$archive" | cut -d' ' -f1)
sed "s/'SKIP'/'$hash'/" PKGBUILD > "$tmp/PKGBUILD"
cd "$tmp"
makepkg --force
