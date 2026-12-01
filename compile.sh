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

cxx="${CXX:-g++-15}"
cxxflags="${CXXFLAGS:- -std=c++20 -fmodules-ts -Wall -g}"

if [ $# -lt 1 ]; then
  echo "Usage:  $0 list-filename [output-name [linkage flags]]" 1>&2
  exit 1
fi

if [ -e "syslibs.txt" ]; then
  mkdir -p gcm.cache
  while read -r x; do
    [ -z "$x" ] && continue
    if ! find gcm.cache -name "${x}.gcm" -print -quit | grep -q .; then
      echo $cxx $cxxflags -x c++-system-header -c $x
      $cxx $cxxflags -x c++-system-header -c $x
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
  echo $cxx $cxxflags -c $x
  $cxx $cxxflags -c $x
done < "$1"

echo $cxx *.o $name $link
$cxx *.o $name $link
