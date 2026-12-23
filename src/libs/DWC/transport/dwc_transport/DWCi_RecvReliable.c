#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

u8 DWCi_GetConnectionAid(void *p);
void DWCi_SetError(s32 kind, s32 code);
u8 DWCi_GetRecvState(u8 aid);
u16 DWCi_GetTransHeaderType(const void *buf);
void DWCi_RecvReliableHeader(u8 aid, const void *buf, s32 size);
void DWCi_RecvReliableBody(u8 aid, const void *buf, s32 size);
void DWCi_RecvReliableSystemData(u8 aid, const void *buf, s32 size);

void DWCi_RecvReliable(void *p, const void *buf, s32 size) {
    u8 aid = DWCi_GetConnectionAid(p);
    u16 type;
    if (aid == 0xff) {
        DWCi_SetError(6, -0x17d68);
        return;
    }
    switch (DWCi_GetRecvState(aid)) {
    case 0:
        type = DWCi_GetTransHeaderType(buf);
        if (type >= 2 && type < 5) {
            DWCi_RecvReliableHeader(aid, buf, size);
        }
        break;
    case 1:
        DWCi_RecvReliableHeader(aid, buf, size);
        break;
    case 2:
        DWCi_RecvReliableBody(aid, buf, size);
        break;
    case 3:
        DWCi_RecvReliableSystemData(aid, buf, size);
        break;
    case 4:
        sTransWork_dwc_transport->conn[aid].unk1D = 1;
        sTransWork_dwc_transport->conn[aid].unk10 = 0;
        sTransWork_dwc_transport->conn[aid].unk18 = 0;
        break;
    default:
        DWCi_SetError(6, -0x17d4a);
        break;
    }
}

#pragma thumb reset
