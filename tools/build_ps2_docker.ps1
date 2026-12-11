$ErrorActionPreference = 'Stop'
$Root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$Image = if ($env:PS2DEV_DOCKER_IMAGE) { $env:PS2DEV_DOCKER_IMAGE } else { 'ps2dev/ps2dev:latest' }

if (-not (Get-Command docker -ErrorAction SilentlyContinue)) {
    throw 'Docker Desktop is required. Install it and make sure Docker is running.'
}

Write-Host "Building project using $Image"
$BuildCommand = @'
set -eu
apk add --no-cache make
export PS2DEV="${PS2DEV:-/usr/local/ps2dev}"
export PS2SDK="${PS2SDK:-$PS2DEV/ps2sdk}"
export GSKIT="${GSKIT:-$PS2DEV/gsKit}"
export PATH="$PS2DEV/bin:$PS2DEV/ee/bin:$PS2DEV/iop/bin:$PS2DEV/dvp/bin:$PS2SDK/bin:$PATH"
make test
make test-sanitize
make clean
make -j2 all
sh tools/ee_size_report.sh build/HKPS2.ELF
'@
& docker run --rm -v "${Root}:/work" -w /work $Image bash -lc $BuildCommand
if ($LASTEXITCODE -ne 0) { throw 'PS2 build failed. See the compiler output above.' }

Write-Host 'PS2 ELF built at build/HKPS2.ELF.'
Write-Host 'To create the ISO, install xorriso on the Windows host/WSL and run `sh tools/make_iso.sh build/HKPS2.ELF` from WSL or a POSIX shell.'
