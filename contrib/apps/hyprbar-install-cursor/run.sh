#!/bin/sh
set -eu
ROOT=$(CDPATH='' cd -- "$(dirname -- "$0")" && pwd)
# NixOS keeps runtime libraries below the current system profile, which is
# not always present in ldconfig's cache.  Make the launcher self-contained.
export LD_LIBRARY_PATH="/run/current-system/sw/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
PYTHON=${PYTHON:-python3}
"$PYTHON" -c 'import sys, tkinter; from PIL import Image, ImageTk, ImageDraw; import ctypes.util; assert sys.version_info >= (3, 10), "Python 3.10+"; assert ctypes.util.find_library("Xcursor"), "libXcursor não encontrada"' 2>/dev/null || {
    printf '%s\n' 'Dependências ausentes: use Python 3.10+ com Tkinter, Pillow com ImageTk e libXcursor. Nenhum pacote foi instalado.' >&2
    exit 1
}
exec "$PYTHON" "$ROOT/app.py" "$@"
