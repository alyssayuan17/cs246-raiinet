#!/bin/bash
# Runs every test listed in suite.txt and compares with the expected output.
# Same file format as tools/runSuite (name.in, name.args, name.out), for
# machines that can't run that Linux binary.
#
# Usage (from the tests folder):
#   ./runTests.sh ../raiinet            check every test
#   ./runTests.sh ../raiinet produce    rewrite every name.out from the
#                                       current program (only do this after
#                                       checking the new output by hand!)

if [ $# -lt 1 ]; then
  echo "Usage: $0 program [produce]" 1>&2
  exit 1
fi

program="$1"
failed=0

for t in $(cat suite.txt); do
  args=""
  if [ -e "$t.args" ]; then args=$(cat "$t.args"); fi

  if [ "$2" = "produce" ]; then
    $program $args < "$t.in" > "$t.out" 2>&1
    echo "produced $t.out"
    continue
  fi

  actual=$($program $args < "$t.in" 2>&1)
  if [ "$actual" != "$(cat "$t.out")" ]; then
    echo "FAIL: $t"
    diff <(echo "$actual") "$t.out" | head -20
    failed=$((failed + 1))
  fi
done

if [ "$2" != "produce" ]; then
  if [ $failed -eq 0 ]; then echo "All tests passed."; else echo "$failed test(s) failed."; fi
fi
