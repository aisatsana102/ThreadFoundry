#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p build
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Wpedantic -pthread \
  -Iinclude -I"$HOME/.local/include" src/*.cpp -lz -o build/scheduler
echo "Built $PWD/build/scheduler"
