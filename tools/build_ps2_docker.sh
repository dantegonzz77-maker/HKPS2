#!/bin/sh
set -eu

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$SCRIPT_DIR/.." && pwd)
IMAGE=${PS2DEV_DOCKER_IMAGE:-ps2dev/ps2dev:latest}

if ! command -v docker >/dev/null 2>&1; then
  echo "ERROR: Docker is required. Install Docker Desktop or Docker Engine first." >&2
  exit 1
fi

cd "$ROOT"
make test
make test-sanitize

echo "Building with official PS2DEV container image: $IMAGE"
docker run --rm \
  -v "$ROOT:/work" \
  -w /work \
  "$IMAGE" \
  bash -lc '
    set -eu
    apk add --no-cache make
    export PS2DEV="${PS2DEV:-/usr/local/ps2dev}"
    export PS2SDK="${PS2SDK:-$PS2DEV/ps2sdk}"
    export GSKIT="${GSKIT:-$PS2DEV/gsKit}"
    export PATH="$PS2DEV/bin:$PS2DEV/ee/bin:$PS2DEV/iop/bin:$PS2DEV/dvp/bin:$PS2SDK/bin:$PATH"
    test -f "$PS2SDK/samples/Makefile.pref" || { echo "PS2SDK sample makefiles not found under $PS2SDK" >&2; exit 2; }
    test -f "$GSKIT/include/gsKit.h" || { echo "gsKit headers not found under $GSKIT" >&2; exit 2; }
    make clean
    make -j2 all
    sh tools/ee_size_report.sh build/HKPS2.ELF
  '

if command -v xorriso >/dev/null 2>&1 || command -v genisoimage >/dev/null 2>&1 || command -v mkisofs >/dev/null 2>&1; then
  sh "$SCRIPT_DIR/make_iso.sh" "$ROOT/build/HKPS2.ELF"
else
  echo "ELF build completed. ISO step skipped: install xorriso, genisoimage, or mkisofs on the host and run:" >&2
  echo "  sh $SCRIPT_DIR/make_iso.sh $ROOT/build/HKPS2.ELF" >&2
fi
