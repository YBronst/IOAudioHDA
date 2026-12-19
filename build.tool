#!/bin/zsh
#
# build.tool - IOAudioHDA
# Double-click to build Build/IOAudioHDA.kext (x86_64, macOS 10.15 and later)
# and Build/Report_Infos, the report tool.
# Requires Xcode (or the Command Line Tools) and git.
# On GitHub Actions (CI set) it does not wait for a key or open Finder.
#
# Copyright (c) 2026 chris1111. All rights reserved.
#

cd "$(dirname "$0")" || exit 1
ROOT="$(pwd)"
NAME="IOAudioHDA"
SRC="$ROOT/IOAudioHDA"
FAMILY="$ROOT/IOAudioFamily"
BUILD="$ROOT/Build"
OBJ="$BUILD/obj"
KEXT="$BUILD/$NAME.kext"

fail() {
    echo ""
    echo "BUILD FAILED: $1"
    echo ""
    if [ -z "$CI" ]; then
        read -k 1 "?Press any key to close..."
    fi
    exit 1
}

echo "=== $NAME build ==="

command -v xcrun >/dev/null 2>&1 || fail "xcrun not found (install Xcode or the Command Line Tools)"
CLANG="$(xcrun -f clang)"
CLANGXX="$(xcrun -f clang++)"
[ -x "$CLANGXX" ] || fail "clang++ not found"

# Kernel headers and libkmod come from the SDK of the installed Xcode (or Command Line Tools).
SDK="$(xcrun --show-sdk-path)"
KHEADERS="$SDK/System/Library/Frameworks/Kernel.framework/Headers"
[ -d "$KHEADERS" ] || fail "Kernel.framework headers not found in $SDK"
[ -f "$SDK/usr/lib/libkmod.a" ] && [ -f "$SDK/usr/lib/libkmodc++.a" ] || fail "libkmod.a / libkmodc++.a not found in $SDK/usr/lib"

RESDIR="$("$CLANG" -print-resource-dir)/include"

COMMON=(
    -target x86_64-apple-macos11.0
    -mkernel
    -nostdinc
    -isystem "$KHEADERS"
    -isystem "$RESDIR"
    -DKERNEL -DKERNEL_PRIVATE -DDRIVER_PRIVATE -DAPPLE -DNeXT
    -O2 -g
)

# Embedded IOAudioFamily: headers include each other locally (never the SDK copies).
AUDIO=(
    -DIOAUDIOFAMILY_SELF_BUILD
    -I"$FAMILY" -I"$FAMILY/PCMBlitterLib"
    -Wno-deprecated-declarations
)

# Keep C++ static destructors in __mod_term_func: the kernel does not export __cxa_atexit.
DTORFLAG=()
if "$CLANGXX" -target x86_64-apple-macos11.0 -mkernel -mllvm -disable-atexit-based-global-dtor-lowering \
        -x c++ -fsyntax-only /dev/null >/dev/null 2>&1; then
    DTORFLAG=(-mllvm -disable-atexit-based-global-dtor-lowering)
fi

rm -rf "$BUILD"
mkdir -p "$OBJ" "$KEXT/Contents/MacOS" || fail "cannot create the Build folder"

echo "Compiling IOAudioFamily (Apple, APSL 2.0)..."
for f in "$FAMILY"/*.cpp "$FAMILY"/PCMBlitterLib/*.cpp; do
    "$CLANGXX" "${COMMON[@]}" "${AUDIO[@]}" "${DTORFLAG[@]}" -fapple-kext -std=gnu++17 -fno-exceptions -fno-rtti \
        -include "$SRC/IOAudioFamilyCompat.h" -w \
        -c "$f" -o "$OBJ/family_$(basename "${f%.cpp}").o" || fail "compile error in $(basename "$f")"
done

echo "Compiling IOAudioHDA..."
for f in "$SRC"/*.cpp; do
    "$CLANGXX" "${COMMON[@]}" "${AUDIO[@]}" "${DTORFLAG[@]}" -fapple-kext -std=gnu++17 -fno-exceptions -fno-rtti \
        -include "$SRC/IOAudioFamilyCompat.h" -Wall -Wextra -Wno-unused-parameter -Wno-inconsistent-missing-override -Wno-#warnings \
        -c "$f" -o "$OBJ/hda_$(basename "${f%.cpp}").o" || fail "compile error in $(basename "$f")"
done
"$CLANG" "${COMMON[@]}" -Wall -std=gnu11 -c "$SRC/kmod_info.c" -o "$OBJ/kmod_info.o" || fail "compile error in kmod_info.c"

echo "Linking..."
CPPOBJS=("$OBJ"/family_*.o "$OBJ"/hda_*.o)
"$CLANGXX" -target x86_64-apple-macos11.0 -mkernel -nostdlib \
    -Xlinker -kext \
    -L"$SDK/usr/lib" \
    "${CPPOBJS[@]}" -lkmodc++ "$OBJ/kmod_info.o" -lkmod \
    -o "$KEXT/Contents/MacOS/$NAME" || fail "link error"

cp "$SRC/Info.plist" "$KEXT/Contents/Info.plist" || fail "cannot copy Info.plist"

echo "Checking..."
plutil -lint "$KEXT/Contents/Info.plist" >/dev/null || fail "Info.plist is not valid"
otool -h "$KEXT/Contents/MacOS/$NAME" | awk 'NR==4 {exit ($5 == 11) ? 0 : 1}' \
    || fail "binary is not a kext bundle (MH_KEXT_BUNDLE)"
if nm -u "$KEXT/Contents/MacOS/$NAME" | grep -q "___cxa_atexit"; then
    fail "binary needs __cxa_atexit, which the kernel does not export"
fi

echo "Building Report_Infos..."
REPORT="$ROOT/Report_Infos"
bash -n "$REPORT/Report_Infos.sh" || fail "Report_Infos.sh has a syntax error"
command -v xxd >/dev/null 2>&1 || fail "xxd not found"
(cd "$REPORT" && xxd -i Report_Infos.sh) > "$OBJ/Report_Infos_script.h" || fail "cannot embed Report_Infos.sh"
"$CLANG" -arch x86_64 -mmacosx-version-min=11.0 -isysroot "$(xcrun --show-sdk-path)" -O2 -Wall \
    -I"$OBJ" "$REPORT/Report_Infos.c" -o "$BUILD/Report_Infos" || fail "compile error in Report_Infos.c"
codesign -s - -f "$BUILD/Report_Infos" >/dev/null 2>&1

rm -rf "$OBJ"
echo ""
echo "BUILD SUCCEEDED: $KEXT"
echo "                 $BUILD/Report_Infos"
if [ -z "$CI" ]; then
    open "$BUILD"
fi
