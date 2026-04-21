#!/usr/bin/env bash
set -euo pipefail

if ! command -v brew >/dev/null 2>&1; then
  echo "Homebrew is not installed. Install it from https://brew.sh/ and re-run this script." >&2
  exit 1
fi

# Ensure Xcode Command Line Tools (for make, clang, etc.)
if ! xcode-select -p >/dev/null 2>&1; then
  echo "Installing Xcode Command Line Tools..."
  xcode-select --install
  echo "Re-run this script after the installation completes." >&2
  exit 0
fi

min_gb=8
free_kb=$(df -k / | awk 'NR==2 {print $4}')
free_gb=$((free_kb / 1024 / 1024))
if [ "$free_gb" -lt "$min_gb" ]; then
  cat >&2 <<EOF
Not enough free disk space (${free_gb}GB). OpenCV install can require several GB.

Free space and retry. Suggested cleanup:
  brew cleanup -s
  rm -rf ~/Library/Caches/Homebrew/*
EOF
  exit 1
fi

# Update Homebrew metadata
brew update

# Core build tools and OpenCV
brew install pkg-config opencv

echo "Setup complete. You can now run: make"
