#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[9];
    u8 unk9;
    u8 padA[0x94 - 0xa];
} UnkSt_02094eb8;

typedef struct {
    u8 pad0[4];
    u32 unk4;
    u8 pad8[4];
    u16 unkC;
    u8 padE[8];
    u8 unk16;
} UnkEnt_02094eb8;

u8 *DWCi_GetMatchCnt(void);
BOOL DWCi_IsGt2Reachable(void);
UnkEnt_02094eb8 *DWCi_NodeInfoList_GetByProfileId(u32);
void DWCi_MakeMatchCommandPacket(UnkSt_02094eb8 *, s32, void *, u32);
u32 DWC_GetMyAID(void);
void DWCi_SendUnreliable(u32, u8, UnkSt_02094eb8 *, u32, u32);
BOOL gpIsBuddy(u32, u32);
s32 DWC_Base64Encode(void *, u32, char *, u32);
s32 DWCi_SendGPBuddyMsgCommand(u32, s32, u32, char *);
s32 DWCi_SendSBMsgCommand(s32, u32, u16, void *, u32);
u64 OS_GetTick(void);
void MIi_CpuCopy32(void *, void *, u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_SendMatchCommand(s32 a0, u32 a1, u32 a2, u16 a3, void *s0, u32 s1) {
    UnkSt_02094eb8 st;
    char buf[0x200];
    s32 ret;
    if (DWCi_IsGt2Reachable()) {
        UnkEnt_02094eb8 *e = DWCi_NodeInfoList_GetByProfileId(a1);
        DWCi_MakeMatchCommandPacket(&st, a0, s0, s1);
        DWCi_SendUnreliable(DWC_GetMyAID(), e->unk16, &st, st.unk9 + 0x14, 0);
        ret = 0;
    } else if (gpIsBuddy(F32(0), a1)) {
        s32 n = 0;
        if (s0 != NULL && s1 != 0) {
            n = DWC_Base64Encode(s0, s1 * 4, buf, 0x200);
        }
        buf[n] = 0;
        ret = DWCi_SendGPBuddyMsgCommand(F32(0), a0, a1, buf);
    } else {
        if (a2 == 0) {
            UnkEnt_02094eb8 *e = DWCi_NodeInfoList_GetByProfileId(a1);
            a2 = e->unk4;
            a3 = e->unkC;
        }
        ret = DWCi_SendSBMsgCommand(a0, a2, a3, s0, s1);
    }
    if (a0 == 2 || a0 == 6 || (u8)(a0 + 0xf8) <= 1) {
        u64 v;
        *(u8 *)(DWCi_GetMatchCnt() + 0x6d8) = a0;
        *(u16 *)(DWCi_GetMatchCnt() + 0x6da) = a3;
        F32(0x6dc) = a2;
        F32(0x760) = a1;
        F32(0x764) = s1;
        v = OS_GetTick();
        *(u64 *)(DWCi_GetMatchCnt() + 0x768) = v;
        if (s0 != NULL && s1 != 0) {
            MIi_CpuCopy32(s0, DWCi_GetMatchCnt() + 0x6e0, s1 * 4);
        }
    }
    return ret;
}

#pragma thumb reset
