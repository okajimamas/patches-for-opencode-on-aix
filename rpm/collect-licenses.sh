#!/bin/sh
# Collect the license texts for the rpm from the original sources. Runs on Linux.
# usage: collect-licenses.sh <opencode checkout after "bun install"> <opentui checkout> <output directory>
set -eu
here=$(cd "$(dirname "$0")/.." && pwd)
bun=$1/node_modules/.bun
core=$2/packages/core
native=$2/packages/native
out=$3
raw=https://raw.githubusercontent.com
mkdir -p "$out"

get() { curl -fsSL "$raw/$1" -o "$out/$2.txt"; }
# The license file of an npm package: <package> <file> <output name>
npm() { cat "$bun/$(echo "$1" | tr / +)"@*/node_modules/"$1/$2" > "$out/$3.txt"; }

# This repository
cp "$here/LICENSE" "$out/opencode-on-aix.txt"
cp "$here/THIRD_PARTY_NOTICES.md" "$out/opencode-on-aix-notices.txt"
cp "$here"/licenses/*.txt "$out/"

# Native library
cp "$core/THIRD_PARTY_LICENSES/GHOSTTY" "$out/opentui-core-ghostty.txt"
cp "$native/zig-deps/yoga/LICENSE" "$out/yoga.txt"
cp "$native/zig-deps/uucode-opentui/LICENSE.md" "$out/uucode.txt"
cp "$native/src/vendor/lcms2/LICENSE" "$out/lcms2.txt"
cp "$native/src/vendor/stb/LICENSE" "$out/stb.txt"
cp "$native/src/vendor/wuffs/LICENSE" "$out/wuffs.txt"
cp "$native/src/vendor/libwebp/COPYING" "$out/libwebp.txt"
cp "$native/src/vendor/libwebp/PATENTS" "$out/libwebp-patents.txt"
uucode=jacobsandlund/uucode/d500967026220f5e283088dc69e95aa79cdaa5a0/licenses
get $uucode/LICENSE_unicode unicode
get $uucode/LICENSE_Bjoern_Hoehrmann utf8-decoder-hoehrmann
gcc=gcc-mirror/gcc/releases/gcc-13.3.0
get $gcc/COPYING3 gcc-gpl-3.0
get $gcc/COPYING.RUNTIME gcc-runtime-exception

# Code inside OpenTUI's JavaScript, and its tree-sitter grammars
npm bun-ffi-structs LICENSE bun-ffi-structs
npm web-tree-sitter LICENSE web-tree-sitter
get tree-sitter/tree-sitter-javascript/v0.25.0/LICENSE tree-sitter-javascript
get tree-sitter/tree-sitter-typescript/v0.23.2/LICENSE tree-sitter-typescript
get tree-sitter-grammars/tree-sitter-markdown/v0.5.1/LICENSE tree-sitter-markdown
get tree-sitter-grammars/tree-sitter-zig/v1.1.2/LICENSE tree-sitter-zig

# npm packages that come without a license file. @npmcli/agent (ISC) and spdx-license-ids (CC0-1.0)
# have none in their source repositories either.
get aws/aws-sdk-js-v3/v3.1099.0/LICENSE npm-aws-sdk
get redis/node-redis/redis@6.2.1/LICENSE npm-redis
get dmtrKovalenko/fff/v0.10.5/LICENSE npm-fff-node
get anomalyco/opentunnel/v0.6.2/LICENSE npm-opentunnel
get sigstore/sigstore-js/@sigstore/verify@3.1.1/LICENSE npm-sigstore-verify
get drizzle-team/drizzle-orm/v1.0.0-rc.5/LICENSE npm-drizzle-orm
get remeda/remeda/v2.26.0/LICENSE npm-remeda
npm data-uri-to-buffer README.md npm-data-uri-to-buffer
npm spdx-exceptions README.md npm-spdx-exceptions
