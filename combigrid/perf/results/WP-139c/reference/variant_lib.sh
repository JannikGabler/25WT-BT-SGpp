#!/usr/bin/env bash
# WP-139b2: builds libsgppcombigrid.so of a source tree with other flags (base library from a snapshot).
# Usage: variant_lib.sh TREE SNAPSHOT_DIR OUT_DIR FLAGS...
set -euo pipefail
tree="$1" snap="$2" out="$3"; shift 3
mkdir -p "$out/obj" "$out/lib"; cp "$snap/lib/libsgppbase.so" "$out/lib/"
export tree out FLAGS="$*"
cd "$tree/combigrid/src"
find sgpp -name '*.cpp' -print0 | xargs -0 -P 14 -I{} bash -c 'o="$out/obj/$(echo "$1" | tr / _).o"; g++ $FLAGS -fPIC -fopenmp -std=c++23 -DNDEBUG -DUSE_GSL=1 -DZLIB=1 -I"$tree/base/src" -I"$tree/combigrid/src" -c "$1" -o "$o"' _ {}
g++ -shared -fopenmp "$out"/obj/*.o -o "$out/lib/libsgppcombigrid.so" -L"$out/lib" -lsgppbase
