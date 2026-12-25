#!/bin/bash
set -euo pipefail

PROJECT_DIR="$(CDPATH= cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"

if [[ "$(uname -s)" != "Darwin" ]]; then
  printf 'This setup script requires macOS.\n' >&2
  exit 1
fi

if [[ ! -f "$PROJECT_DIR/platformio.ini" ]]; then
  printf 'Missing project configuration: %s/platformio.ini\n' "$PROJECT_DIR" >&2
  exit 1
fi

if command -v pio >/dev/null 2>&1; then
  PIO="$(command -v pio)"
elif command -v platformio >/dev/null 2>&1; then
  PIO="$(command -v platformio)"
else
  # Homebrew may be installed but not yet present in this shell's PATH.
  if command -v brew >/dev/null 2>&1; then
    BREW="$(command -v brew)"
  elif [[ -x /opt/homebrew/bin/brew ]]; then
    BREW=/opt/homebrew/bin/brew
  elif [[ -x /usr/local/bin/brew ]]; then
    BREW=/usr/local/bin/brew
  else
    printf 'Install Homebrew from https://brew.sh, then rerun this script.\n' >&2
    exit 1
  fi

  printf 'Installing PlatformIO with Homebrew...\n'
  "$BREW" install platformio
  PIO="$("$BREW" --prefix)/bin/pio"
fi

"$PIO" --version
printf 'Initializing project dependencies in %s...\n' "$PROJECT_DIR"
# The existing platformio.ini already defines the board and framework.
"$PIO" pkg install --project-dir "$PROJECT_DIR"

printf '\nSetup complete. Build the firmware with:\n'
printf '  "%s" run --project-dir "%s" -e d1_mini\n' "$PIO" "$PROJECT_DIR"
