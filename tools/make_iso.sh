#!/bin/sh
set -eu

if [ "$#" -ge 1 ] && [ -n "$1" ]; then
  ELF_PATH=$1
else
  ELF_PATH=build/HKPS2.ELF
fi
if [ "$#" -ge 2 ] && [ -n "$2" ]; then
  OUTPUT_PATH=$2
else
  OUTPUT_PATH=build/HKPS2.iso
fi

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$SCRIPT_DIR/.." && pwd)
BUILD_DIR="$ROOT/build"
STAGE="$BUILD_DIR/iso-root"

case "$ELF_PATH" in
  /*) ;;
  *) ELF_PATH="$ROOT/$ELF_PATH" ;;
esac
case "$OUTPUT_PATH" in
  /*) OUTPUT="$OUTPUT_PATH" ;;
  *) OUTPUT="$ROOT/$OUTPUT_PATH" ;;
esac

if [ ! -f "$ELF_PATH" ]; then
  echo "ERROR: ELF not found: $ELF_PATH" >&2
  exit 1
fi

# Refuse to package a host executable or arbitrary file as a PS2 boot ELF.
# PS2 homebrew targets a 32-bit little-endian MIPS executable (EM_MIPS=8).
if ! command -v od >/dev/null 2>&1; then
  echo "ERROR: 'od' is required to validate the ELF header." >&2
  exit 1
fi
set -- $(od -An -tu1 -j0 -N4 "$ELF_PATH")
if [ "$#" -ne 4 ] || [ "$1" -ne 127 ] || [ "$2" -ne 69 ] || [ "$3" -ne 76 ] || [ "$4" -ne 70 ]; then
  echo "ERROR: file is not an ELF executable: $ELF_PATH" >&2
  exit 1
fi
set -- $(od -An -tu1 -j4 -N2 "$ELF_PATH")
if [ "$#" -ne 2 ] || [ "$1" -ne 1 ] || [ "$2" -ne 1 ]; then
  echo "ERROR: expected a 32-bit little-endian ELF for PS2." >&2
  exit 1
fi
set -- $(od -An -tu1 -j16 -N4 "$ELF_PATH")
if [ "$#" -ne 4 ]; then
  echo "ERROR: ELF header is truncated." >&2
  exit 1
fi
ELF_TYPE=$(( $1 + ($2 * 256) ))
ELF_MACHINE=$(( $3 + ($4 * 256) ))
if [ "$ELF_TYPE" -ne 2 ] || [ "$ELF_MACHINE" -ne 8 ]; then
  echo "ERROR: expected ET_EXEC / EM_MIPS (32-bit little-endian PS2 ELF)." >&2
  echo "       Found e_type=$ELF_TYPE, e_machine=$ELF_MACHINE." >&2
  exit 1
fi

if command -v genisoimage >/dev/null 2>&1; then
  ISO_TOOL=genisoimage
elif command -v mkisofs >/dev/null 2>&1; then
  ISO_TOOL=mkisofs
elif command -v xorriso >/dev/null 2>&1; then
  ISO_TOOL=xorriso
else
  echo "ERROR: install xorriso, genisoimage, or mkisofs to build the OPL ISO." >&2
  exit 1
fi

mkdir -p "$BUILD_DIR"
rm -rf "$STAGE"
mkdir -p "$STAGE"
cp "$ELF_PATH" "$STAGE/HKPS_000.01"
printf 'BOOT2 = cdrom0:\\HKPS_000.01;1\r\nVER = 1.00\r\n' > "$STAGE/SYSTEM.CNF"

set -- -o "$OUTPUT" -V HKPS2 -sysid PLAYSTATION \
  -A HKPS2 -publisher 'PS2 homebrew prototype' -iso-level 1 -l "$STAGE"
case "$ISO_TOOL" in
  xorriso) xorriso -as mkisofs "$@" ;;
  *) "$ISO_TOOL" "$@" ;;
esac

echo "Created $OUTPUT"
echo "Boot ELF validated as 32-bit little-endian MIPS ET_EXEC."
echo "This ISO is still an untested homebrew build; verify it on the target PS2/OPL setup."
