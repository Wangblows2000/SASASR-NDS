#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u8 pad10[7];
    u8 unk17;
} UnkStruct_02099978;

u8 *DWCi_GetMatchCnt(void);
u64 OS_GetTick(void);
BOOL gpIsBuddy(u32, u32);
UnkStruct_02099978 *DWCi_NodeInfoList_GetSelf(void);
s32 DWCi_GetMathRand32(s32);
s32 DWCi_SendMatchCommand(s32, u32, u32, u32, u32 *, s32);

#define F64(o) (*(u64 *)(DWCi_GetMatchCnt() + (o)))
#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F16(o) (*(u16 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_SendResvCommand(u32 a0, s32 a1) {
    u32 arr[16];
    u32 x = 0;
    u32 y = 0;
    u64 t;
    UnkStruct_02099978 *e;
    u32 f;

    if (a1 != 0 || (F32(0x5d8) == 0 && F16(0x5d4) == 0)) {
        F32(0x638) = 1;
        t = OS_GetTick();
        F64(0x63c) = t;
        F32(0x67c) = 0;
        return 0;
    }
    if (F8(0x15) == 0) {
        x = F32(0x558);
        y = F16(0x560);
        F32(0x67c) = a0;
    } else {
        F32(0x67c) = a0;
        if (!gpIsBuddy(*(u32 *)DWCi_GetMatchCnt(), a0)) {
            x = F32(0x558);
            y = F16(0x560);
        }
    }
    if (F8(0x15) == 3 || (F32(0x798) != 0 && gpIsBuddy(*(u32 *)DWCi_GetMatchCnt(), a0))) {
        F8(0x7b6) = 0;
        F32(0x644) = 30000;
    } else {
        F8(0x7b6) = 5;
        F32(0x644) = 12000;
    }
    t = OS_GetTick();
    F64(0x648) = t;
    F32(0x638) = 0;
    e = DWCi_NodeInfoList_GetSelf();
    arr[0] = F8(0x15);
    arr[1] = e->unk4;
    arr[2] = e->unkC;
    arr[3] = e->unk8;
    arr[4] = e->unkE;
    arr[5] = e->unk17;
    arr[6] = F32(0x798);
    arr[7] = F32(0x7b0);
    arr[8] = F32(0x7bc);
    F32(0x634) = DWCi_GetMathRand32(-2) + 1;
    arr[9] = F32(0x634);
    f = 0;
    if (F32(0x5a4) != 0) {
        f = 1;
    }
    arr[10] = f;
    return DWCi_SendMatchCommand(1, a0, x, y, arr, 0xb);
}

#pragma thumb reset
