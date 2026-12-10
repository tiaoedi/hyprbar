#!/bin/sh
# Run the full unit/GUI suite in a virtual display so results do not depend
# on the developer's real session. Requires: python3 with tkinter and
# Pillow (ImageTk), libXcursor, lua/luac, librsvg2/cairo and an Xcursor
# theme (the smoke test renders real previews); see README.md.
set -eu
cd "$(dirname "$0")"
export PYTHONDONTWRITEBYTECODE="${PYTHONDONTWRITEBYTECODE:-1}"
exec xvfb-run -a python3 -m unittest discover -q
