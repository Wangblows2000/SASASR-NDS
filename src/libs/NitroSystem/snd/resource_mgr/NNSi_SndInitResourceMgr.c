/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sLocks_resource_mgr[];

void NNSi_SndInitResourceMgr(void) {
    *(u32 *)((u8 *)sLocks_resource_mgr + 0x8) = 0;
    *(u32 *)sLocks_resource_mgr = 0;
    *(u32 *)((u8 *)sLocks_resource_mgr + 0x4) = 0;
}

#pragma thumb reset
