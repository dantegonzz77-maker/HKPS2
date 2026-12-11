#!/usr/bin/env python3
"""Guard the PS2 IOP/RPC startup sequence against regressions."""

from pathlib import Path


def require(condition, message):
    if not condition:
        raise SystemExit("FAIL: " + message)


root = Path(__file__).resolve().parents[1]
helper = (root / "src/ps2_startup.h").read_text(encoding="utf-8")

require(helper.count("SifInitRpc(0);") == 2,
        "startup helper must initialize RPC before and after the IOP reset")
reset_at = helper.find('while (!SifIopReset("", 0))')
sync_at = helper.find("while (!SifIopSync())")
rpc_again_at = helper.find("SifInitRpc(0);", helper.find("SifInitRpc(0);") + 1)
require(-1 not in (reset_at, sync_at, rpc_again_at) and
        reset_at < sync_at < rpc_again_at,
        "required order is IOP reset, IOP sync, then RPC reinitialization")

for relative in ("src/main.c", "src/diagnostic.c"):
    source = (root / relative).read_text(encoding="utf-8")
    require('#include "ps2_startup.h"' in source,
            relative + " must include the shared startup helper")
    prepare_at = source.find("hkps2_prepare_iop();")
    video_at = source.find("gsKit_init_global();")
    require(prepare_at >= 0 and video_at >= 0 and prepare_at < video_at,
            relative + " must prepare the IOP before gsKit initialization")
    require("SifInitRpc(0);" not in source,
            relative + " must not bypass the shared IOP startup sequence")

print("PS2 IOP/RPC startup order: PASS")
