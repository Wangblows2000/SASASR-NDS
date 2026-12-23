#include <nitro/types.h>

#pragma thumb on

u8 *DWCi_GetMatchCnt(void);
s32 DWCi_GetHostState(void);
BOOL DWCi_NodeInfoList_IsUnconnected(s32);
void DWCi_ClearStoppedMeshInfo(void);
u64 OS_GetTick(void);
s32 *DWCi_NodeInfoList_GetSelf(void);
s32 DWCi_CheckResvCommandFromNewClient(s32, u32, u16, u32, u32, u32, u32, u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_CheckResvCommand(s32 a0, u32 a1, u16 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3) {
    s32 ret;
    *(u8 *)(DWCi_GetMatchCnt() + 0x7b4) = 1;
    switch (DWCi_GetHostState()) {
    case 1:
        if (DWCi_NodeInfoList_IsUnconnected(a0)) {
            if (F32(0x5a4) == 0) {
            if (F32(0x61c) == 1) {
                if (F32(0x57c) == 0) {
                    u64 v;
                    u8 *p;
                    F32(0x5a4) = 1;
                    DWCi_ClearStoppedMeshInfo();
                    ret = 2;
                    v = OS_GetTick();
                    p = DWCi_GetMatchCnt();
                    *(u32 *)(p + 0x768) = (u32)v;
                    *(u32 *)(p + 0x76c) = (u32)(v >> 32);
                } else {
                    ret = 4;
                }
            } else {
                ret = 4;
            }
        } else if (F32(0x61c) == 3) {
            s32 *e = DWCi_NodeInfoList_GetSelf();
            if (a0 == F32(0x554)) {
                if (*e < a0) {
                    u64 v;
                    u8 *p;
                    ret = 2;
                    v = OS_GetTick();
                    p = DWCi_GetMatchCnt();
                    *(u32 *)(p + 0x768) = (u32)v;
                    *(u32 *)(p + 0x76c) = (u32)(v >> 32);
                } else {
                    ret = 0xff;
                }
            } else {
                ret = 4;
            }
        } else {
            ret = 4;
        }
        } else {
            ret = 3;
            *(u8 *)(DWCi_GetMatchCnt() + 0x7b4) = 0x14;
        }
        break;
    case 0:
    case 2:
        ret = DWCi_CheckResvCommandFromNewClient(a0, a1, a2, a3, s0, s1, s2, s3);
        break;
    }
    return ret;
}

#pragma thumb reset
