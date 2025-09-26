#!/bin/bash

# Test runner script for ThingSpeak tests
# This script builds and runs the host-side unit tests

set -euo pipefail  # Exit on any error, unset var, or pipefail

echo "=== ThingSpeak Test Runner ==="

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
HOST_DIR="$SCRIPT_DIR/host"
BUILD_DIR="$HOST_DIR/build"

echo "Using host dir: $HOST_DIR"
echo "Using build dir: $BUILD_DIR"

# Ensure a clean build directory to avoid stale CMakeCache from other paths
if [ -d "$BUILD_DIR" ]; then
	echo "Cleaning previous build directory to avoid CMake cache path mismatches..."
	rm -rf "$BUILD_DIR"
fi
mkdir -p "$BUILD_DIR"

echo "Configuring with CMake..."
cmake -S "$HOST_DIR" -B "$BUILD_DIR" > /dev/null

echo "Building tests..."
cmake --build "$BUILD_DIR" -- -j

# Run the tests
echo "Running tests..."
echo "=========================="
"$BUILD_DIR/thingspeak_tests"
echo "=========================="
echo "All tests completed successfully!"