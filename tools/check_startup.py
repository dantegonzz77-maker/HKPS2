#!/usr/bin/env python3
"""Guard the historical graphics-first startup sequence."""

from pathlib import Path


def require(condition, message):
    if not condition:
        raise SystemExit("FAIL: " + message)


root = Path(__file__).resolve().parents[1]
main = (root / "src/main.c").read_text(encoding="utf-8")
diagnostic = (root / "src/diagnostic.c").read_text(encoding="utf-8")

for relative, source in (("src/main.c", main), ("src/diagnostic.c", diagnostic)):
    video_at = source.find("gsKit_init_global();")
    submit_at = source.find("gsKit_queue_exec(gs);")
    flip_at = source.find("gsKit_sync_flip(gs);")
    require(video_at >= 0 and submit_at > video_at and flip_at > submit_at,
            relative + " must initialize video and submit frames in queue/flip order")
    require("hkps2_prepare_iop" not in source and "SifIopReset" not in source,
            relative + " must not reboot/reset the IOP on the graphics startup path")

rpc_at = main.find("SifInitRpc(0);")
video_setup_at = main.find("gsKit_set_test(gs, GS_ZTEST_OFF);")
pad_load_at = main.find('SifLoadModule("rom0:SIO2MAN"')
require(rpc_at > video_setup_at >= 0 and pad_load_at > rpc_at,
        "game must initialize RPC only after graphics, immediately before pad modules")
require("SifInitRpc(0);" not in diagnostic,
        "graphics-only diagnostic must not initialize RPC")
require("gsKit_clear(gs," in diagnostic and "gsKit_prim_sprite(" not in diagnostic,
        "diagnostic must isolate framebuffer clear/flip without sprite drawing")

print("Historical graphics-first startup sequence: PASS")
