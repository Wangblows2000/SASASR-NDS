#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
} UnkEnt_02097898;

u8 *DWCi_GetMatchCnt(void);
s32 DWC_GetState(void);
void DWCi_SetMatchStatus(u32);
void DWCi_ClearNewNodeInfo(void);
BOOL DWCi_SendCancelMatchSynCommand(u32, u32);
s32 DWCi_NodeInfoList_GetCount(void);
UnkEnt_02097898 *DWCi_NodeInfoList_GetByIndex(s32);
u32 DWCi_GetAidFromProfileId(u32, u32);
u32 DWCi_GetClientAidBitmap(u32);
void DWCi_RestartFromCancel(u32);
u64 OS_GetTick(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F16(o) (*(u16 *)(DWCi_GetMatchCnt() + (o)))
#define F64(o) (*(u64 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_ProcessCancelMatchSynCommand(u32 a, s32 b, u32 c) {
    u64 now;
    u64 v;
    u32 k;
    s32 i;

    if (DWC_GetState() != 5) {
        return TRUE;
    }
    switch (b) {
    case 0xd:
        if (F32(0x61c) != 7) {
            DWCi_SetMatchStatus(7);
            F32(0x680) = c;
            if (F32(0x57c) != 0) {
                F32(0x57c) = 0;
            }
            DWCi_ClearNewNodeInfo();
        }
        if (!DWCi_SendCancelMatchSynCommand(a, 0xe)) {
            return FALSE;
        }
        break;
    case 0xe:
        if (F32(0x61c) == 0x11) {
            now = OS_GetTick();
            if (((now - F64(0x660)) * 64 / 0x82ea) / 2 > 300) {
                v = ((now - F64(0x660)) * 64 / 0x82ea) / 2 - 300;
                if (F16(0x632) < v) {
                    F16(0x632) = v;
                }
            }
            k = DWCi_GetAidFromProfileId(a, 0);
            if (k != 0xff) {
                F32(0x654) |= 1 << k;
            }
            if (DWCi_GetClientAidBitmap(1) == F32(0x654)) {
                for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
                    if (!DWCi_SendCancelMatchSynCommand(DWCi_NodeInfoList_GetByIndex(i)->unk0, 0xf)) {
                        return FALSE;
                    }
                }
                DWCi_SetMatchStatus(0x12);
            }
        } else {
            if (!DWCi_SendCancelMatchSynCommand(a, 0xf)) {
                return FALSE;
            }
        }
        break;
    case 0xf:
        if (F32(0x61c) == 7) {
            DWCi_RestartFromCancel(2);
        }
        break;
    }
    return TRUE;
}

#pragma thumb reset
