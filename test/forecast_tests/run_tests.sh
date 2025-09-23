#!/bin/bash

# Test runner script for Forecast tests
# This script builds and runs the host-side unit tests

set -e  # Exit on any error

echo "=== Forecast Test Runner ==="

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
./forecast_tests
echo "=========================="
echo "All tests completed successfully!"