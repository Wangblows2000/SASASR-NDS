#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

u8 DWCi_GetRecvState(u8 aid);
u16 DWCi_GetTransHeaderType(const void *buf);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

void DWCi_RecvReliableHeader(u8 aid, const void *buf, s32 size) {
    W33Conn *c = &sTransWork_dwc_transport->conn[aid];
    u16 type;
    W33Hdr hdr;
    c->unk1E = DWCi_GetRecvState(aid);
    type = DWCi_GetTransHeaderType(buf);
    switch (type) {
    case 0:
        break;
    case 1:
        if (size != 8) {
            return;
        }
        MI_CpuCopy8(buf, &hdr, 8);
        *(volatile u32 *)&hdr.size = hdr.size;
        c->unk18 = hdr.size;
        c->unk10 = 0;
        if (c->recvBuf != NULL && c->recvBufSize >= c->unk18) {
            c->unk1D = 2;
        } else {
            c->unk1D = 4;
        }
        break;
    case 2:
    case 3:
    case 4:
        c->unk1D = 3;
        break;
    }
    c->type = type;
}

#pragma thumb reset
