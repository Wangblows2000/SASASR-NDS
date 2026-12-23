#include <w12/wlent.h>

#pragma thumb on

BOOL WirelessClientLink_GetNextHost(UnkStruct_wlents *o, u32 *idx, void *buf, u32 *out4, u8 *outA, u8 *outB) {
    BOOL ret = FALSE;
    u32 lock = OS_DisableInterrupts();
    u32 i = *idx + 1;
    UnkStruct_wlent *e;
    if (i < o->count) {
        *idx = i;
        e = o->ents[i];
        MIi_CpuCopyFast(e->data58, buf, 0x70);
        *out4 = e->unk4;
        *outA = !(e->flags53 & 1);
        *outB = (e->flags53 & 2) ? 1 : 0;
        ret = TRUE;
    }
    OS_RestoreInterrupts(lock);
    return ret;
}

#pragma thumb reset
