#include <nitro/types.h>
#include "libs/NitroSystem/snd/resource_mgr.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void NNSi_SndInitResourceMgr(void) {
    *(u32 *)((u8 *)((u8 *)&sLocks_resource_mgr) + 0x8) = 0;
    *(u32 *)((u8 *)&sLocks_resource_mgr) = 0;
    *(u32 *)((u8 *)((u8 *)&sLocks_resource_mgr) + 0x4) = 0;
}

#pragma thumb reset
