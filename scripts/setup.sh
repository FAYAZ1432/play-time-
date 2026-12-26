#!/usr/bin/env bash
# يجهّز أدوات البناء داخل مجلد المشروع (.deps) بدون صلاحيات مدير:
# CMake (إن لم يكن مثبتًا على الجهاز) ومكتبة raylib الجاهزة من إصدارها الرسمي.
# كل ملف يُتحقق من بصمته sha256 قبل فكه.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p .deps

RAYLIB_VER=6.2
RAYLIB_SHA=586bbc32f3596d439382b1c5dbc6c1c573eb7e1d00fe92be7d4deb116883720d
CMAKE_VER=4.5.2
CMAKE_SHA=0a00a79ae6bf9f829d9b88a9b1a770db7a5d6fc188cc18cdec698916ec9c257a

fetch() { # الرابط، البصمة، المجلد الهدف
    local url="$1" sha="$2" dest="$3" tmp
    [ -f "$dest/.ok" ] && return 0
    echo "تنزيل $(basename "$url")"
    tmp="$(mktemp)"
    curl -fL --retry 3 --progress-bar -o "$tmp" "$url"
    echo "$sha  $tmp" | sha256sum -c --quiet -
    rm -rf "$dest"; mkdir -p "$dest"
    tar -xzf "$tmp" -C "$dest" --strip-components=1 --no-same-owner
    rm -f "$tmp"; touch "$dest/.ok"
}

command -v g++ >/dev/null || { echo "المترجم g++ غير موجود. ثبّته بالأمر: sudo apt install g++"; exit 1; }

fetch "https://github.com/raysan5/raylib/releases/download/$RAYLIB_VER/raylib-${RAYLIB_VER}_linux_amd64.tar.gz" "$RAYLIB_SHA" .deps/raylib
if ! command -v cmake >/dev/null; then
    fetch "https://github.com/Kitware/CMake/releases/download/v$CMAKE_VER/cmake-$CMAKE_VER-linux-x86_64.tar.gz" "$CMAKE_SHA" .deps/cmake
fi
echo "الأدوات جاهزة."
