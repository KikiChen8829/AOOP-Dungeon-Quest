#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."

BUILD_DIR=$(mktemp -d)
trap 'rm -rf "$BUILD_DIR"' EXIT

CXX="${CXX:-g++}"
FLAGS=(-std=c++17 -Wall -Wextra -Isrc)

echo "=== Character System Tests ==="
"$CXX" "${FLAGS[@]}" \
    tests/test_entity.cpp src/Entity.cpp \
    -o "$BUILD_DIR/test_entity"
"$BUILD_DIR/test_entity"

echo "=== Battle System Tests ==="
"$CXX" "${FLAGS[@]}" \
    tests/test_battle.cpp src/Entity.cpp src/Battle.cpp \
    -o "$BUILD_DIR/test_battle"
"$BUILD_DIR/test_battle"

echo "=== Inventory System Tests ==="
"$CXX" "${FLAGS[@]}" \
    tests/test_inventory.cpp \
    -o "$BUILD_DIR/test_inventory"
"$BUILD_DIR/test_inventory"

echo "=== All unit tests passed! ==="
