#!/usr/bin/env bash
# Compile and run every example. Usage: ./run_all.sh [folder]
set -u
cd "$(dirname "$0")" || exit 1
mkdir -p build
pass=0
fail=0
for src in ${1:-[0-9]*}/*.cpp; do
    name=$(basename "$src" .cpp)
    echo "=== $src"
    if g++ -std=c++17 -Wall -Wextra -O1 "$src" -o "build/$name" && "build/$name"; then
        pass=$((pass + 1))
    else
        echo "FAILED: $src"
        fail=$((fail + 1))
    fi
done
echo
echo "Passed: $pass  Failed: $fail"
[ "$fail" -eq 0 ]
