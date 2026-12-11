# Build guide: PS2 test build

This repository currently contains an original metroidvania prototype for PS2, not a finished Hollow Knight conversion. The source is testable on a normal PC. GitHub Actions currently builds the PS2 ELF and OPL ISO using the PS2DEV toolchain and gsKit container.

## Fast route with Docker

1. Install Docker Desktop (Windows/macOS) or Docker Engine (Linux).
2. Open a terminal in the project folder.
3. Run `make test` to test the gameplay logic on the host.
4. Run `sh tools/build_ps2_docker.sh`.
5. If the toolchain container builds the ELF successfully, the script creates `build/HKPS2.iso` when `xorriso`, `genisoimage`, or `mkisofs` is installed on the host.

The script uses the official `ps2dev/ps2dev:latest` development image. The PS2DEV project documents this image as its development container. If the container or toolchain layout has changed, the script stops with a clear error rather than creating a fake ELF.

## CI route (no local PS2 toolchain)

1. Create an empty GitHub repository.
2. Upload the contents of this project to the repository root (including `.github/workflows/ps2-build.yml`).
3. Push to the `main` or `master` branch.
4. Open the repository's **Actions** tab and open **PS2 build**.
5. After a successful run, download the artifact named `HKPS2-test-build`. It contains `HKPS2.ELF` and `HKPS2.iso`.

You can also start the workflow manually using **Run workflow**.

## Manual PS2DEV setup

The official PS2DEV documentation currently describes the environment variables below. Adjust the installation path if you installed it elsewhere:

```sh
export PS2DEV=/usr/local/ps2dev
export PS2SDK=$PS2DEV/ps2sdk
export GSKIT=$PS2DEV/gsKit
export PATH="$PS2DEV/bin:$PS2DEV/ee/bin:$PS2DEV/iop/bin:$PS2DEV/dvp/bin:$PS2SDK/bin:$PATH"
make clean all
```

After a successful ELF build, install an ISO authoring program and run:

```sh
sh tools/make_iso.sh build/HKPS2.ELF
```

The ISO script validates that `BOOT.ELF` is a 32-bit little-endian MIPS executable before creating the disc image. It refuses host executables, dummy files, and arbitrary data.

The CI artifact also includes `SHA256SUMS.txt`. After extracting the artifact, run `sha256sum -c SHA256SUMS.txt` from the extracted folder to verify the ELF and ISO files.

## What success means

A successful build produces a technically valid PS2 ELF and a disc image with `SYSTEM.CNF` and `BOOT.ELF`. It does **not** prove that the game runs correctly. Test in PCSX2 first, then on a PS2/OPL setup. Input response, video mode, rendering, stability, load performance and memory use still need real runtime tests.

## 32 MiB memory target

The project has a 32 MiB Emotion Engine RAM design budget. The current size report measures only game structures on the host compiler; it does not measure the PS2 executable's peak RAM use. Before calling the port compliant, profile the compiled ELF plus runtime allocations, stacks, gsKit/DMA queues and any future audio/asset buffers in PCSX2 and on hardware.
