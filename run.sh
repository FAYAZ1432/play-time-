#!/usr/bin/env bash
# يجهّز الأدوات إن لزم، ويبني اللعبة، ويشغّلها.
set -euo pipefail
cd "$(dirname "$0")"
./scripts/setup.sh
CMAKE="$(command -v cmake || echo .deps/cmake/bin/cmake)"
"$CMAKE" -S . -B build >/dev/null
"$CMAKE" --build build --parallel "$(nproc)"
exec ./build/masna-alhayat "$@"
