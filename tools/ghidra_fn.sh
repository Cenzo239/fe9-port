#!/bin/sh
# tools/ghidra_fn.sh fn_X: print the Ghidra C draft of one function from $GHIDRA_C (default: ../ghidra_c next to the repo)
a=$(echo $1 | sed 's/fn_//'); c=$(printf "%08X" $(( 0x$a & ~0x3FFF )))
awk -v n="// $1 @" 'index($0,n)==1{p=1;print;next} /^\/\/ fn_.* @ 0x/{if(p)exit} p' "${GHIDRA_C:-$(dirname "$0")/../../ghidra_c}/$c.c"
