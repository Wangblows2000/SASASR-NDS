#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

W33Conn *DWCi_GetTransConnection(u8 aid);
void *DWC_Alloc(s32 heap, u32 size);
void DWC_Free(s32 heap, void *p, u32 size);
void DWCi_SetError(s32 kind, s32 code);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void DWCi_ProcessMatchSyncPacket(u8 aid, u16 type, void *buf);

void DWCi_RecvReliableSystemData(u8 aid, const void *buf, s32 size) {
    W33Conn *c = DWCi_GetTransConnection(aid);
    void *p;
    c->unk1D = c->unk1E;
    switch (c->type) {
    case 2:
    case 3:
    case 4:
        p = DWC_Alloc(4, size);
        if (p == NULL) {
            DWCi_SetError(9, -0x17ae9);
            return;
        }
        MI_CpuCopy8(buf, p, size);
        DWCi_ProcessMatchSyncPacket(aid, c->type, p);
        DWC_Free(4, p, 0);
        break;
    }
}

#pragma thumb reset
