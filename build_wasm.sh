#!/usr/bin/env bash

set -euo pipefail

SRC_DIR="$(dirname "${BASH_SOURCE[0]}")"
BUILD_DIR=${1:-build-wasm}
PORT="${2:-8000}"

if ! command -v emcmake >/dev/null 2>&1; then
    echo "Error: emcmake not found. Run source ./emsdk_env.sh?"
    exit 1
fi

emcmake cmake -S "$SRC_DIR" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD_DIR" -j

echo "Serving $BUILD_DIR at http://localhost:${PORT} ..."
python3 -m http.server "$PORT" -d "$BUILD_DIR/wasm"
