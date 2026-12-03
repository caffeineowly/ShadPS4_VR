#!/usr/bin/env bash
# SPDX-FileCopyrightText: Copyright 2026 Shadps4_vr contributors
# SPDX-License-Identifier: GPL-2.0-or-later
# Packs a Windows build of Shadps4_vr into dist/, named with its version (git describe), as is
# the folder inside: Shadps4_vr-v0.1.1-2-g20c2141-win64.zip. PACKAGE_NAME (default
# Shadps4_vr-win64) is the name the version goes into, before "-win64"; a branch name in both
# is said once (Shadps4_vr-game-win64 + game-fix-3-g1234567 makes
# Shadps4_vr-game-fix-3-g1234567-win64). Older zips of that name go from dist/.
#   package.sh <build-dir>
set -euo pipefail
repo=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
build=$1
if [ -L "$repo/externals/glslang" ]; then
    # Shared externals (symlinks in a worktree) would always count as changes; check the rest.
    version=$(git -C "$repo" describe --always 2>/dev/null || echo unknown)
    git -C "$repo" diff-index --quiet HEAD -- . ':(exclude)externals' || version=$version-dirty
else
    version=$(git -C "$repo" describe --always --dirty 2>/dev/null || echo unknown)
fi
base=${PACKAGE_NAME:-Shadps4_vr-win64}
stem=${base%-win64}
branch=${stem#Shadps4_vr-}
if [ "$branch" != "$stem" ] && [[ "$version" == "$branch"-* ]]; then
    name=Shadps4_vr-$version-win64
else
    name=$stem-$version-win64
fi
stage=$(mktemp -d)
trap 'rm -rf "$stage"' EXIT
out=$stage/$name
mkdir -p "$out/licenses"

cp "$build/shadps4.exe" "$out/"
printf "%s\nbuilt %s\n" "$version" "$(date -u +%Y-%m-%dT%H:%MZ)" > "$out/VERSION.txt"
# Any DLLs the build produced next to the executable (normally none: everything is static).
find "$build" -maxdepth 1 -name '*.dll' -exec cp {} "$out/" \;

cp "$repo/cross-win64/README-VR.txt" "$out/README-VR.txt"
cp "$repo/cross-win64/vr.json.example" "$out/vr.json.example"
cp "$repo/cross-win64/Start-VR.bat" "$out/Start-VR.bat"
cp "$repo/PROJECT.md" "$out/PROJECT.md" 2>/dev/null || true
cp "$repo/LICENSE" "$out/licenses/shadPS4-GPL-2.0-or-later.txt"
cp -r "$repo/LICENSES" "$out/licenses/shadPS4-LICENSES"
cp "$repo/externals/openxr-sdk/LICENSE" "$out/licenses/OpenXR-SDK-Apache-2.0.txt"
# Licenses of the statically linked third-party libraries.
for dir in "$repo"/externals/*/; do
    lib=$(basename "$dir")
    for f in LICENSE LICENSE.txt LICENSE.md COPYING COPYING.txt LICENCE NOTICE; do
        [ -f "$dir/$f" ] && cp "$dir/$f" "$out/licenses/$lib-$f"
    done
done

mkdir -p "$repo/dist"
rm -f "$repo/dist/$base.zip" "$repo/dist/$stem"-*-win64.zip
(cd "$stage" && zip -qr9 "$repo/dist/$name.zip" "$name")
ls -la "$repo/dist/$name.zip"
