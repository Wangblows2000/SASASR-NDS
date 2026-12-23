#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

extern u8 data_0210eee8[];
extern u8 data_0210eeec[];
u8 DWCi_GetConnectionAid(void *p);
void DWCi_SetError(s32 kind, s32 code);
s32 strncmp(const void *a, const void *b, u32 n);
s32 memcmp(const void *a, const void *b, u32 n);
void DWCi_ProcessGT2MatchCommand(const void *buf, s32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
BOOL DWC_IsServerMyself(void);
u8 DWC_GetMyAID(void);
void DWCi_SendUnreliable(u8 type, u8 aid, const void *buf, s32 size, s32 mode);
u64 OS_GetTick(void);

void DWCi_RecvUnreliable(void *p, u8 *buf, s32 size) {
    u32 mask;
    W33RecvCb cb;
    s32 relay;
    s32 mine;
    u8 aid;
    u8 i;
    W33Conn *conn;
    aid = DWCi_GetConnectionAid(p);
    relay = 0;
    mine = 0;
    if (aid == 0xff) {
        DWCi_SetError(6, -0x17d68);
        return;
    }
    if ((u32)size >= 0x14 && strncmp(buf, data_0210eeec, 4) == 0) {
        DWCi_ProcessGT2MatchCommand(buf, size);
        return;
    }
    if (size >= 8 && memcmp(buf, data_0210eee8, 3) == 0) {
        relay = 1;
    }
    if (relay == 1) {
        aid = buf[3];
        MI_CpuCopy8(buf + 4, &mask, 4);
        if (DWC_IsServerMyself() == 0) {
            u8 me = DWC_GetMyAID();
            mine = 1;
            if (!(mask & (1 << me))) {
                return;
            }
        } else {
            for (i = 0; i < 32; i++) {
                if (mask & (1 << i)) {
                    if (i == DWC_GetMyAID()) {
                        mine = 1;
                    } else {
                        DWCi_SendUnreliable(aid, i, buf, size, 0);
                    }
                }
            }
        }
        if (!mine) {
            return;
        }
    }
    conn = &sTransWork_dwc_transport->conn[aid];
    if (relay == 1) {
        buf += 8;
        size -= 8;
    }
    if (conn->recvBuf != NULL && conn->recvBufSize >= size) {
        cb = sTransWork_dwc_transport->recvCb;
        if (cb != NULL) {
            cb(aid, buf, size, sTransWork_dwc_transport->recvArg);
        }
        if (sTransWork_dwc_transport->unk708 != 0 && conn->unk2C != 0) {
            *(u64 *)conn->time = OS_GetTick();
        }
    }
}

#pragma thumb reset
