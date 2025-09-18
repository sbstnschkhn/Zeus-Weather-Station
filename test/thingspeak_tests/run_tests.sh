#!/bin/bash

# Test runner script for ThingSpeak tests
# This script builds and runs the host-side unit tests

set -e  # Exit on any error

echo "=== ThingSpeak Test Runner ==="

# Change to the host test directory
cd "$(dirname "$0")/host"

# Create build directory if it doesn't exist
mkdir -p build

# Build the tests
echo "Building tests..."
cd build
cmake .. > /dev/null
make

# Run the tests
echo "Running tests..."
echo "=========================="
./thingspeak_tests
echo "=========================="
echo "All tests completed successfully!"