#!/bin/bash
set -euo pipefail

if (( $# > 1 )); then
    echo "Usage: $0 [source file]" >&2
    exit 2
fi

if (( $# == 0 )); then
    sources=()
    for source in main.c main.cpp Main.hs Main.java main.py; do
        if [[ -f $source ]]; then
            sources+=("$source")
        fi
    done
    if (( ${#sources[@]} != 1 )); then
        echo "Expected one solution file; pass its path explicitly." >&2
        exit 2
    fi
    set -- "${sources[0]}"
fi

source=$1
if [[ $source == -* && $source != - ]]; then
    source=./$source
fi

digest=$(
    case $source in
        *.c|*.cpp) cpp -dD -P "$source" | tr -d '[:space:]' ;;
        *.hs|*.java|*.py) cat -- "$source" ;;
        -) cpp -dD -P | tr -d '[:space:]' ;;
        *) echo "Unsupported source file: $source" >&2; exit 2 ;;
    esac | md5sum
)
printf '%.6s\n' "$digest"
