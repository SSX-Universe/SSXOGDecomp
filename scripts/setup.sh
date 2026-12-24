#!/bin/bash
# Makes the disc directory and downloads the compiler into tools/cc/.
# The compiler is the one docs/notes/compiler_versions.md settles on: Sony ee-gcc 2.9-991111 as decomp.me
# publishes it. It is a native Linux binary, so no wine is needed.
set -e

TOP=$(cd "$(dirname "$0")/.."; pwd)
CC_VERSION="ee-gcc2.9-991111"
CC_URL="https://github.com/decompme/compilers/releases/download/compilers/${CC_VERSION}.tar.xz"
CC_SHA256="99cb5db603cd985b50fc6851157020ad69489f2227309ccf825bd43ac7bc19dd"
DEST="$TOP/tools/cc/ee-991111"

echo "Making disc directory"
mkdir -p "$TOP/disc"

if [ -d "$DEST" ]; then
    echo "$DEST already exists, nothing to download."
    exit 0
fi

tmp=$(mktemp -d)
echo "Downloading $CC_URL..."
wget -qO "$tmp/cc.tar.xz" "$CC_URL"
echo "$CC_SHA256  $tmp/cc.tar.xz" | sha256sum -c -
mkdir -p "$DEST"
tar -xJf "$tmp/cc.tar.xz" -C "$DEST"
rm -rf "$tmp"
echo "Compiler extracted to $DEST. Copy your NTSC-U disc files into $TOP/disc."
