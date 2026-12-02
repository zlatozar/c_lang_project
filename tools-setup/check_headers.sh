#!/bin/sh
# Compile every library header by itself to prove it includes what it needs.
cd "$(dirname "$0")/../src/libs" || exit 1
status=0
for h in */include/*/*.h; do
  printf '#include "%s"\n' "${h#*/include/}" > /tmp/test.c
  cc -std=c17 -fsyntax-only -Ilang/include -Idata_structs/include \
     -Ialgorithms/include -Ilogger/include /tmp/test.c || { echo "FAIL: $h"; status=1; }
done
rm -f /tmp/test.c
exit $status
