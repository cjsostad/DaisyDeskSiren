#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
exe=$(mktemp)
trap 'rm -f "$exe"' EXIT
dsp=DaisySP/Source
"${CXX:-c++}" -O2 -std=c++14 -Itests -I"$dsp" -I"$dsp/Utility" \
    tests/playback.cpp "$dsp/Synthesis/oscillator.cpp" "$dsp/Filters/svf.cpp" \
    "$dsp/Control/adsr.cpp" -o "$exe"
"$exe"
