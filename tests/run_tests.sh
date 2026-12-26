#!/usr/bin/env bash
# يشغّل كل الاختبارات. الصور تُحفظ في build/shots، والحفظ في مجلد مؤقت كي لا يمس تقدمك.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build/shots
python3 tests/test_arabic.py
XDG_DATA_HOME="$(mktemp -d)" ./build/masna-alhayat --selftest build/shots
