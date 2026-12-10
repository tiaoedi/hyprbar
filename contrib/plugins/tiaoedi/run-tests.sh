#!/bin/sh
# Run every Lua test of the bundled plugins (calculator, wellbeing).
# Each test file takes the plugin directory as its first argument.
set -eu
ROOT=$(CDPATH='' cd -- "$(dirname -- "$0")" && pwd)
LUA=${LUA:-lua}
status=0
for plugin in "$ROOT"/*/; do
    [ -d "$plugin/tests" ] || continue
    for test_file in "$plugin"tests/*.lua; do
        printf '== %s\n' "${test_file#"$ROOT"/}"
        if ! "$LUA" "$test_file" "${plugin%/}"; then
            status=1
        fi
    done
done
exit "$status"
