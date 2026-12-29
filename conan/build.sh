#!/usr/bin/env bash
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [ -f "$HOME/.conan-venv/bin/activate" ]; then
    source "$HOME/.conan-venv/bin/activate"
fi

conan profile detect --exist-ok
conan create "$SCRIPT_DIR" --build=missing -s build_type=Release
