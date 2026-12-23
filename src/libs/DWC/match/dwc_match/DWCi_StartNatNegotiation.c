#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u32 unk10;
    u16 unk14;
    u8 unk16;
    u8 unk17;
} UnkStruct_02094c8c;

u8 *DWCi_GetMatchCnt(void);
u32 ServerBrowserGetMyPublicIPAddr(u32);
u32 SOC_GetHostID(void);
BOOL DWCi_IsPrivateIp(u32);
u16 DWCi_GetMathRand32(u32);
u32 gt2GetLocalPort(u32);
s32 DWCi_SendMatchCommand(s32, u32, u32, u16, u32 *, s32);
s32 DWCi_DoNatNegotiationAsync(void *);
u32 gt2GetSocketSOCKET(u32);
void DWCi_NNCompletedCallback(s32, u32, s32, void *);

#define F64(o) (*(u64 *)(DWCi_GetMatchCnt() + (o)))
#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F16(o) (*(u16 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_StartNatNegotiation(s32 a0, u32 a1, UnkStruct_02094c8c *a2) {
    s32 ret = 0;
    BOOL flag;
    if (a0 == 0) {
        a1 = (u16)F32(0x678) | (F16(0x5fa) << 16);
        if (a2->unk17 != 0) {
            if (a2->unk4 == ServerBrowserGetMyPublicIPAddr(F32(0x5e0))) {
                a2->unk10 = a2->unk8;
                a2->unk14 = a2->unkE;
                flag = FALSE;
            } else {
                flag = TRUE;
            }
        } else if (DWCi_IsPrivateIp(SOC_GetHostID())) {
            flag = TRUE;
        } else {
            a2->unk10 = a2->unk4;
            a2->unk14 = a2->unkC;
            flag = FALSE;
        }
        if (flag) {
            F16(0x5fa) = DWCi_GetMathRand32(0x10000);
            F32(0x618) = a1;
        } else {
            u32 arr[2];
            s32 r;
            arr[0] = SOC_GetHostID();
            arr[1] = gt2GetLocalPort(**(u32 **)(DWCi_GetMatchCnt() + 4));
            r = DWCi_SendMatchCommand(6, a2->unk0, a2->unk4, a2->unkC, arr, 2);
            F8(0x6d9) = 0;
            if (r != 0) {
                return 2;
            }
            F32(0x618) = 0;
        }
        F8(0x610) = 0;
        F8(0x611) = 0;
        F16(0x612) = a2->unkC;
        F32(0x614) = a2->unk4;
    } else {
        F8(0x610) = 1;
        flag = TRUE;
        F8(0x611) = 0;
        F16(0x612) = 0;
        F32(0x614) = 0;
        F32(0x618) = a1;
    }
    if (flag) {
        ret = DWCi_DoNatNegotiationAsync(DWCi_GetMatchCnt() + 0x610);
    } else {
        u32 h = gt2GetSocketSOCKET(**(u32 **)(DWCi_GetMatchCnt() + 4));
        DWCi_NNCompletedCallback(0, h, 0, DWCi_GetMatchCnt() + 0x610);
        F64(0x608) = 0;
    }
    return ret;
}

#pragma thumb reset
