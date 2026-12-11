#ifndef HKPS2_PS2_STARTUP_H
#define HKPS2_PS2_STARTUP_H

#include <sifrpc.h>
#include <iopcontrol.h>

/*
 * OPL and other ELF loaders can leave different IOP modules resident.
 * Reboot to the console's standard ROM IOP configuration, wait for it to
 * finish, then reconnect the EE-side RPC client before using IOP services.
 */
static void hkps2_prepare_iop(void)
{
    SifInitRpc(0);

    while (!SifIopReset("", 0)) {
    }
    while (!SifIopSync()) {
    }

    SifInitRpc(0);
}

#endif
