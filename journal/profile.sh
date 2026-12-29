#!/bin/sh
# Usage: ./journal/profile.sh 01-quiescence
# Profiles the Release bench for 10 seconds and saves journal/<name>.svg
set -e
[ -n "$1" ] || { echo "usage: $0 <name>"; exit 1; }
cd "$(dirname "$0")/.."
cmake --build build-release --target bench

samples=$(mktemp)
./build-release/bench 1000 > /dev/null &
bench=$!
trap 'kill $bench 2>/dev/null; rm -f "$samples"' EXIT
sample $bench 10 -file "$samples" > /dev/null 2>&1

# The perl line shortens names, e.g. "bench`inCheck(Board.const&" to "inCheck"
stackcollapse-sample.awk "$samples" \
    | perl -pe 's/^Thread[^;]*;+//; s/[^;` ]*`//g; s/\([^; ]*//g' \
    | stackcollapse-recursive.pl \
    | flamegraph.pl --title "BubbleGum $1" --countname samples > "journal/$1.svg"
echo "saved journal/$1.svg"
