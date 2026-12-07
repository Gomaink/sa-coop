#!/usr/bin/env bash
set -euo pipefail

if [[ $# -lt 2 || $# -gt 3 ]]; then
    echo "Usage: $0 <game-directory> <wine-prefix> [ru|en|pt-BR]"
    exit 1
fi

GAME_DIR="$(realpath -e -- "$1")"
PREFIX="$(realpath -m -- "$2")"

command -v wine >/dev/null || {
    echo "Wine is not installed."
    exit 1
}

for file in gta_sa.exe coop.asi vorbisFile.dll coop/coop-server.exe; do
    if [[ ! -f "$GAME_DIR/$file" ]]; then
        echo "Missing required file: $file"
        exit 1
    fi
done

if [[ $# -eq 3 ]]; then
    python3 "$(dirname -- "${BASH_SOURCE[0]}")/game_language.py"         "$GAME_DIR" "$3"
fi

export WINEPREFIX="$PREFIX"
export WINEDLLOVERRIDES="vorbisfile=n,b"
export WINEDEBUG="${WINEDEBUG:--all}"

cd "$GAME_DIR"
exec wine ./gta_sa.exe
