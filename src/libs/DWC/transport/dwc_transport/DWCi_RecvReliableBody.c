#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

u8 DWCi_GetRecvState(u8 aid);
void DWCi_SetError(s32 kind, s32 code);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
u64 OS_GetTick(void);

void DWCi_RecvReliableBody(u8 aid, const void *buf, s32 size) {
    W33Conn *c = &sTransWork_dwc_transport->conn[aid];
    s32 total;
    if (DWCi_GetRecvState(aid) == 2) {
        if (c->unk10 + size > c->recvBufSize) {
            DWCi_SetError(6, -0x17d54);
            return;
        }
        MI_CpuCopy8(buf, (u8 *)c->recvBuf + c->unk10, size);
    }
    c->unk10 += size;
    total = c->unk18;
    if (c->unk10 == total) {
        c->unk1D = 1;
        c->unk10 = 0;
        c->unk18 = 0;
        if (sTransWork_dwc_transport->recvCb) {
            sTransWork_dwc_transport->recvCb(aid, c->recvBuf, total, sTransWork_dwc_transport->recvArg);
        }
    }
    if (sTransWork_dwc_transport->unk708 && c->unk2C) {
        *(u64 *)c->time = OS_GetTick();
    }
}

#pragma thumb reset
