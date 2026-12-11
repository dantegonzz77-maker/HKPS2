#!/bin/sh
set -eu
ELF=${1:-build/HKPS2.ELF}
[ -f "$ELF" ] || { echo "ELF not found: $ELF" >&2; exit 1; }

SIZE_TOOL=
for candidate in \
  mips64r5900el-ps2-elf-size \
  mipsel-ps2-elf-size \
  ee-size; do
  if command -v "$candidate" >/dev/null 2>&1; then SIZE_TOOL=$candidate; break; fi
done
if [ -z "$SIZE_TOOL" ]; then
  echo "No PS2/MIPS size utility found. Install PS2DEV and add its bin directory to PATH." >&2
  exit 2
fi

echo "Static ELF section sizes (not peak runtime RAM):"
"$SIZE_TOOL" "$ELF"
echo
echo "Reminder: this table does not include runtime heap/stack high-water, gsKit/DMA buffers, IOP RAM, or GS VRAM."
echo "Use PCSX2 and hardware profiling before claiming compliance with the 32 MiB EE RAM ceiling."
