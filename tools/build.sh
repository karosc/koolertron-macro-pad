#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
# Build in a NEW directory. Dependencies must already be installed (see README).
set -euo pipefail

package_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
upstream_commit=dd43959ae5c08d8a28d38a1acf7b04e86b14a344
build_root="${1:-$package_root/build-work}"
if [[ -e "$build_root" ]]; then
    echo "Choose a new build directory; refusing to overwrite: $build_root" >&2
    exit 1
fi
for program in git make python3 qmk arm-none-eabi-gcc; do
    command -v "$program" >/dev/null || { echo "Missing dependency: $program" >&2; exit 1; }
done

mkdir -p -- "$build_root"
build_root="$(cd -- "$build_root" && pwd)"
git init "$build_root/qmk"
git -C "$build_root/qmk" remote add origin https://github.com/vial-kb/vial-qmk.git
git -C "$build_root/qmk" fetch --depth 1 origin "$upstream_commit"
git -C "$build_root/qmk" checkout --detach FETCH_HEAD
git -C "$build_root/qmk" apply "$package_root/tools/patches/vial-reset-hooks.patch"
git -C "$build_root/qmk" apply "$package_root/tools/patches/vial-extra-tap-dances.patch"
git -C "$build_root/qmk" submodule update --init --depth 1 lib/chibios lib/chibios-contrib lib/printf lib/lufa
mkdir -p "$build_root/qmk/keyboards/cmkb"
cp -R "$package_root/keyboards/cmkb/c9_v2" "$build_root/qmk/keyboards/cmkb/"
mkdir -p "$build_root/artifacts"

cd "$build_root/qmk"
unset QMK_USERSPACE
for keymap in default vial; do
    SKIP_GIT=yes make "cmkb/c9_v2:$keymap" -j"${JOBS:-2}"
    target="cmkb_c9_v2_$keymap.uf2"
    test -s ".build/$target"
    cp ".build/$target" "$build_root/artifacts/"
done
echo "Firmware is in $build_root/artifacts"
