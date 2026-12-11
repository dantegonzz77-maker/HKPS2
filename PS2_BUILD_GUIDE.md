# Build guide: PS2 test build

This repository contains an original metroidvania prototype for PS2, not a finished Hollow Knight conversion. GitHub Actions builds the PS2 ELF and OPL ISO with the PS2DEV toolchain and gsKit.

## Fast route with Docker

1. Install Docker Desktop or Docker Engine.
2. Open a terminal in the project folder.
3. On Linux, macOS or WSL, run `sh tools/build_ps2_docker.sh`. It runs host tests and sanitizers, builds the PS2 ELF, reports static ELF sections and creates the ISO if an ISO authoring tool is installed on the host.
4. On Windows PowerShell, run `.\tools\build_ps2_docker.ps1`. It builds and reports the ELF; create the ISO from WSL using `sh tools/make_iso.sh build/HKPS2.ELF`.

The helpers use the official `ps2dev/ps2dev:latest` development image. They stop with an error rather than creating a fake ELF if the toolchain or required files are missing.

## CI route (no local PS2 toolchain)

1. Push the project, including `.github/workflows/ps2-build.yml`, to a GitHub repository.
2. Open the repository's **Actions** tab and select **PS2 build**.
3. After a successful run, download the artifact named `HKPS2-test-build`. It contains `HKPS2.ELF`, `HKPS2.iso`, `HKPS2.map`, `HKPS2-size.txt`, `ISO-VERIFY.txt`, `SHA256SUMS.txt` and the ready-to-copy `OPL_APPS/HKPS2/` folder.

For direct OPL APPS launching, copy the folder `OPL_APPS/HKPS2` from the artifact into the USB drive's `APPS/` folder. The final layout is `PENDRIVE/APPS/HKPS2/HKPS2.ELF` plus `title.cfg`.

After extracting the artifact, run:

```sh
sha256sum -c SHA256SUMS.txt
```

Both the ELF and ISO should report `OK`.

## Manual PS2DEV setup

Set these environment variables to match your installation:

```sh
export PS2DEV=/usr/local/ps2dev
export PS2SDK=$PS2DEV/ps2sdk
export GSKIT=$PS2DEV/gsKit
export PATH="$PS2DEV/bin:$PS2DEV/ee/bin:$PS2DEV/iop/bin:$PS2DEV/dvp/bin:$PS2SDK/bin:$PATH"
make clean all
```

After a successful ELF build, install `xorriso`, `genisoimage` or `mkisofs`, then run:

```sh
sh tools/make_iso.sh build/HKPS2.ELF
```

The ISO script validates that `BOOT.ELF` is a 32-bit little-endian MIPS `ET_EXEC` before creating a disc image containing `SYSTEM.CNF` and `BOOT.ELF`. It refuses host executables, dummy files and arbitrary data.

## What success means

A successful automated build confirms that the source compiled with the PS2DEV toolchain, the ELF header is valid for a 32-bit little-endian MIPS executable, and the ISO contains the expected boot files. It does **not** prove that the game runs correctly. Test in PCSX2 first, then on a physical PS2 with OPL. Controller response, video mode, rendering, stability, performance and runtime memory still need testing.

## 32 MiB memory target

The current PS2 ELF has about 207 KiB of static sections (`.text`, `.data` and `.bss`). This is a static baseline, not peak runtime memory. It excludes stack high-water, heap use, gsKit/DMA buffers and other runtime allocations. Profile the compiled ELF and runtime allocations in PCSX2 and on hardware before claiming full 32 MiB compliance.
