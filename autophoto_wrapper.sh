#!/usr/bin/env bash
set -euo pipefail

# Absolute path to the compiled binary
BIN="/Users/gergoszabo/LocalOnly/autophoto/autophoto"

# Pass every selected file to the binary
"$BIN" "$@"