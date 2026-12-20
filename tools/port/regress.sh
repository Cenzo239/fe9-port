#!/bin/sh
# regress.sh: the port's standard scenarios in parallel with pass/fail checks (docs/port/REGRESS.md)
#   tools/port/regress.sh [-j N] [--only REGEX] [--accept] [--list]
cd "$(dirname "$0")/../.." || exit 2
exec python3 -I tools/port/regress.py "$@"
