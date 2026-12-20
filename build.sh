#!/bin/sh
# Configure with the locally installed tools (no downloads), then build.
set -e
cd "$(dirname "$0")"
python3 configure.py --dtk build/tools/dtk --objdiff build/tools/objdiff-cli \
    --compilers build/compilers --wrapper build/tools/wibo --binutils build/binutils "$@"
ninja
