#!/usr/bin/env bash
set -euo pipefail
DEST="${1:?Provide Linux x86_64 toolchain directory}"
mkdir -p "$DEST"
cd "$DEST"
archive=lean-4.30.0-rc2-linux.tar.zst
url="https://github.com/leanprover/lean4/releases/download/v4.30.0-rc2/$archive"
digest=5b51625f154f0a13b37bd892f1d95f79e9fd5b9f0d095b4126215ee2bc8dbe86
if [ ! -f "$archive" ]; then
    curl --fail --location --retry 2 --connect-timeout 30 --max-time 900 --output "$archive.partial" "$url"
    mv "$archive.partial" "$archive"
fi
printf '%s  %s\n' "$digest" "$archive" | sha256sum -c - >&2
tar --zstd -xf "$archive"
"$PWD/lean-4.30.0-rc2-linux/bin/lean" --version >&2
printf '%s\n' "$PWD/lean-4.30.0-rc2-linux/bin/lean"
