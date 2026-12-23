#include <nitro/types.h>

#pragma thumb on

void DC_FlushAll(void);
void DC_StoreRange(u32 addr, u32 size);
void DC_InvalidateRange(u32 addr, u32 size);
void DC_WaitWriteBufferEmpty(void);

void CARDi_InvalidateDCache(u32 addr, u32 size, u32 limit) {
    u32 ofs;
    if (size >= limit) {
        DC_FlushAll();
        return;
    }
    ofs = addr & 0x1f;
    if (ofs != 0) {
        addr -= ofs;
        DC_StoreRange(addr, 0x20);
        DC_StoreRange(addr + size, 0x20);
        size += 0x20;
    }
    DC_InvalidateRange(addr, size);
    DC_WaitWriteBufferEmpty();
}

#pragma thumb reset
