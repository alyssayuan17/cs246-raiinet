#!/bin/bash
# Use this script to compile your .cc files in dependency order.
# Assumes existence of syslibs.txt contains a list of any system
# libraries imported.
#
# Arguments:
#   $1 = name of file containing list of .cc files
#   $2 = name of the output file (defaults to a.out if not specified)
#   $3 = linker options e.g. "-lX11"

set -euo pipefail

if [[ "$(uname -s)" == "Darwin" ]]; then
  # macOS: use Apple clang by default.
  cxx="${CXX:-c++}"
  cxxflags="${CXXFLAGS:--std=c++20 -Wall -g}"
  cxxh=""
else
  # Linux/Waterloo: prefer CS246 wrappers if available.
  cxx="${CXX:-g++20}"
  cxxflags="${CXXFLAGS:--std=c++20 -fmodules-ts -Wall -g}"
  cxxh="${CXXH:-g++20h}"
fi

if [ $# -lt 1 ]; then
  echo "Usage:  $0 list-filename [output-name [linkage flags]]" 1>&2
  exit 1
fi

if [[ "$(uname -s)" != "Darwin" ]] && [ -e "syslibs.txt" ]; then
  mkdir -p gcm.cache
  while read -r x; do
    [ -z "$x" ] && continue

    if command -v "$cxxh" >/dev/null 2>&1; then
      echo "$cxxh" "$x"
      "$cxxh" "$x"
    else
      echo "$cxx" $cxxflags -x c++-system-header -c "$x"
      "$cxx" $cxxflags -x c++-system-header -c "$x"
    fi
  done < "syslibs.txt"
fi

name=""
link=""
if [ $# -ge 2 ]; then
  name="-o $2"
fi
if [ $# -ge 3 ]; then
  link="$3"
fi

while read -r x; do
  [ -z "$x" ] && continue
  echo "$cxx" $cxxflags -c "$x"
  "$cxx" $cxxflags -c "$x"
done < "$1"

echo "$cxx" *.o $name $link
$cxx *.o $name $link
