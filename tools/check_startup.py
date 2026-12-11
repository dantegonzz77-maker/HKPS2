#!/usr/bin/env python3
"""Prevent regressions in the known-good PS2 graphics startup sequence."""

from pathlib import Path


def require(condition, message):
    if not condition:
        raise SystemExit("FAIL: " + message)


root = Path(__file__).resolve().parents[1]

for relative in ("src/main.c", "src/diagnostic.c"):
    source = (root / relative).read_text(encoding="utf-8")
    rpc_at = source.find("SifInitRpc(0);")
    video_at = source.find("gsKit_init_global();")
    submit_at = source.find("gsKit_queue_exec(gs);")
    flip_at = source.find("gsKit_sync_flip(gs);")

    require(rpc_at >= 0 and video_at >= 0 and rpc_at < video_at,
            relative + " must initialize RPC before gsKit")
    require("hkps2_prepare_iop" not in source and "SifIopReset" not in source,
            relative + " must not reset the OPL/emulator IOP before graphics")
    require(submit_at >= 0 and flip_at >= 0 and submit_at < flip_at,
            relative + " must submit the GS frame before sync/flip")

diagnostic = (root / "src/diagnostic.c").read_text(encoding="utf-8")
require(diagnostic.count("gsKit_prim_sprite(") == 3,
        "diagnostic must retain the three large color sprites")

print("Known-good PS2 graphics startup sequence: PASS")
