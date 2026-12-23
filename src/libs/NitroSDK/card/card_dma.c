#include <nitro/types.h>
#include "libs/NitroSDK/card/card_dma.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

#pragma thumb on

void *CARDi_GetDmaInterface(u32 type) {
    void *r = 0;
    BOOL f = (type & 0x10) != 0;
    type &= ~0x10;
    if (type <= 3) {
        if (!f) {
            r = data_020fe43c;
        } else {
            OS_Terminate();
        }
    }
    return r;
}

void CARDi_InvalidateICache(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 >= (u32)(s32)p2) {
        IC_InvalidateAll();
        return;
    }
    ((s32 (*)())IC_InvalidateRange)();
}

void CARDi_InvalidateDCache(u32 addr, u32 size, u32 limit) {
    u32 ofs;
    if (size >= limit) {
        DC_FlushAll();
        return;
    }
    ofs = addr & 0x1f;
    if (ofs != 0) {
        addr -= ofs;
        DC_StoreRange((void *)addr, 0x20);
        DC_StoreRange((void *)(addr + size), 0x20);
        size += 0x20;
    }
    DC_InvalidateRange((void *)addr, size);
    DC_WaitWriteBufferEmpty();
}

#pragma thumb reset

