#!/bin/bash
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for test in Test Progressions IntroTest CorrectionTest Stress ViewportTest; do
  "${CXX:-c++}" -std=c++17 -O3 "ToneLens/$test.cpp" -o "$tmp/$test"
  "$tmp/$test"
done
"${CXX:-c++}" -std=c++17 -O3 -pthread -Iharness harness/reset.cpp -o "$tmp/reset"
HOME="$tmp" "$tmp/reset"
