#!/bin/sh
# Host tests: plain g++, no PlatformIO, no hardware. Run from anywhere:
#   test/run.sh            (CXX=clang++ test/run.sh to pick a compiler)
set -u
ROOT=$(cd "$(dirname "$0")/.." && pwd)
OUT=$(mktemp -d)
trap 'rm -rf "$OUT"' EXIT
status=0

# build_and_run <name> <source under src/>...
build_and_run() {
  name=$1
  shift
  sources=""
  for s in "$@"; do sources="$sources $ROOT/src/$s"; done
  # $sources is split on purpose.
  if ${CXX:-g++} -std=c++17 -Wall -Wextra \
       -I"$ROOT/test/stubs" -I"$ROOT/test" -I"$ROOT/src" \
       "$ROOT/test/$name.cpp" $sources -o "$OUT/$name"; then
    "$OUT/$name" || status=1
  else
    echo "$name: build FAILED"
    status=1
  fi
}

build_and_run test_codec  nissan_crc.cpp
build_and_run test_leaf   leaf_translation.cpp nissan_crc.cpp
build_and_run test_env200 env200_translation.cpp nissan_crc.cpp

exit $status
