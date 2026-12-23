#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u8 pad4[0x12];
    u8 unk16;
} UnkEnt_02097a48;

u8 *DWCi_GetMatchCnt(void);
u64 OS_GetTick(void);
u64 _ll_udiv(u64, u64);
UnkEnt_02097a48 *DWCi_NodeInfoList_GetByIndex(s32);
BOOL DWCi_SendCancelMatchSynCommand(u32, u32);
BOOL DWCi_CloseClientsExcept(u32);
s32 DWCi_NodeInfoList_GetCount(void);
void DWCi_RestartFromCancel(u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_ProcessCancelMatchSynTimeout(void) {
    u64 ms;
    s32 i;
    if (F32(0x61c) == 7 || F32(0x61c) == 0x11 || F32(0x61c) == 0x12) {
        u64 now = OS_GetTick();
        ms = _ll_udiv((now - *(u64 *)(DWCi_GetMatchCnt() + 0x660)) << 6, 0x82ea);
    } else {
        return TRUE;
    }
    switch (F32(0x61c)) {
    case 7:
        if (ms > 6000) {
            if (!DWCi_SendCancelMatchSynCommand(DWCi_NodeInfoList_GetByIndex(0)->unk0, 0xe)) {
                return FALSE;
            }
        }
        break;
    case 0x11:
        if (ms > 6000) {
            F8(0x62d)++;
            if (F8(0x62d) > 5) {
                if (!DWCi_CloseClientsExcept(F32(0x654))) {
                    return FALSE;
                }
                if (DWCi_NodeInfoList_GetCount() > 1) {
                    u64 v;
                    u8 *p;
                    F8(0x62d) = 0;
                    v = OS_GetTick();
                    p = DWCi_GetMatchCnt();
                    *(u32 *)(p + 0x660) = (u32)v;
                    *(u32 *)(p + 0x664) = (u32)(v >> 32);
                } else {
                    DWCi_RestartFromCancel(2);
                }
            } else {
                for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
                    UnkEnt_02097a48 *e = DWCi_NodeInfoList_GetByIndex(i);
                    if (!(F32(0x654) & (1 << e->unk16))) {
                        if (!DWCi_SendCancelMatchSynCommand(e->unk0, 0xd)) {
                            return FALSE;
                        }
                    }
                }
            }
        }
        break;
    case 0x12:
        if (ms > *(u16 *)(DWCi_GetMatchCnt() + 0x632)) {
            DWCi_RestartFromCancel(2);
        }
        break;
    }
    return TRUE;
}

#pragma thumb reset
