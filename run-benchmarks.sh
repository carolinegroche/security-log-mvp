#!/bin/sh
set -eu
cd "$(dirname "$0")"
out="${1:-benchmark-results}"
mkdir -p "$out"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
flags="-std=c11 -Wall -Wextra -Werror"
gcc $flags baseline.c -o "$work/baseline"
gcc $flags optimized.c -o "$work/optimized"
for n in 1 100000 1000000 5000000; do
    "$work/baseline" "$n" > "$work/list.csv"
    "$work/optimized" "$n" > "$work/array.csv"
    diff -u "$work/list.csv" "$work/array.csv"
done
: > "$out/construction.txt"
for level in 0 2 3; do
    gcc $flags -O"$level" -DPAIRED benchmark.c baseline.c optimized.c -o "$work/benchmark"
    for n in 100000 1000000 5000000; do
        printf 'O%s ' "$level" >> "$out/construction.txt"
        "$work/benchmark" "$n" > "$out/O$level-$n.csv" 2>> "$out/construction.txt"
    done
done
