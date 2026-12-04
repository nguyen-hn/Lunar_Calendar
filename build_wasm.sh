#!/usr/bin/env bash

set -euo pipefail

SRC_DIR="$(dirname "${BASH_SOURCE[0]}")"}
BUILD_DIR=${1:-build-wasm}
PORT="${2:-8000}"


emcmake cmake -S "$SRC_DIR" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD_DIR" -j

echo "Serving $BUILD_DIR at http://localhost:${PORT} ..."
