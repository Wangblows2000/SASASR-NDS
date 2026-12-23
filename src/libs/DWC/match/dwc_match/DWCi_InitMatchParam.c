#include <nitro/types.h>

#pragma thumb on

u8 *DWCi_GetMatchCnt(void);
u16 DWCi_GetMathRand32(u32);
void MIi_CpuClear32(u32, void *, u32);
void MI_CpuFill8(void *, u32, u32);
void DWCi_ClearStoppedMeshInfo(void);
s32 DWCi_GetHostState(void);
void DWCi_SetMatchStatus(u32);
void DWCi_NodeInfoList_Clear(void);
void DWCi_ClearNewNodeInfo(void);

#define F64(o) (*(u64 *)(DWCi_GetMatchCnt() + (o)))
#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F16(o) (*(u16 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_InitMatchParam(s32 a0) {
    F8(0xc) = 0;
    F8(0x5f8) = 0;
    F16(0x5fa) = DWCi_GetMathRand32(0x10000);
    F32(0x5fc) = 0;
    F64(0x600) = 0;
    F64(0x608) = 0;
    F8(0x620) = 0;
    F8(0x62a) = 0;
    F8(0x62b) = 0;
    F8(0x62c) = 0;
    F8(0x62d) = 0;
    F8(0x628) = 0;
    F8(0x629) = 0;
    F16(0x632) = 0;
    F64(0x658) = 0;
    F64(0x668) = 0;
    MIi_CpuClear32(0, DWCi_GetMatchCnt() + 0x6d8, 0x98);
    F32(0x5a4) = 0;
    DWCi_ClearStoppedMeshInfo();
    if (a0 == 2) {
        if (DWCi_GetHostState() == 2) {
            DWCi_SetMatchStatus(0xd);
            return;
        }
        if (DWCi_GetHostState() == 1) {
            DWCi_SetMatchStatus(1);
            return;
        }
        return;
    }
    F8(0x18) = 0;
    F32(0x5dc) = 0;
    F32(0x5e4) = 0;
    F16(0x630) = 0;
    F8(0x621) = 0;
    F32(0x638) = 0;
    F64(0x63c) = 0;
    F32(0x644) = 0;
    F64(0x648) = 0;
    F32(0x650) = 0;
    F32(0x67c) = 0;
    MIi_CpuClear32(0, DWCi_GetMatchCnt() + 0x610, 0xc);
    F32(0x788) = 0;
    F32(0x78c) = 0;
    F8(0x794) = 0;
    F8(0x7a8) = 1;
    F32(0x7ac) = 0;
    F8(0x16) = 0;
    F8(0xd) = 0;
    F32(0x7b8) = 0;
    F32(0x7c0) = 0;
    DWCi_NodeInfoList_Clear();
    DWCi_ClearNewNodeInfo();
    F32(0x57c) = 0;
    if (a0 == 1) {
        if (F8(0x15) == 0 || F8(0x15) == 1) {
            DWCi_SetMatchStatus(0x16);
            return;
        }
        return;
    }
    F8(0x14) = 0;
    F8(0x17) = 0;
    *(char *)(DWCi_GetMatchCnt() + 0x4c) = 0;
    F32(0x680) = 0;
    F8(0x62e) = 0;
    F64(0x670) = 0;
    F32(0x778) = 0;
    F32(0x77c) = 0;
    MI_CpuFill8(DWCi_GetMatchCnt() + 0x7bc, 0, 4);
}

#pragma thumb reset
