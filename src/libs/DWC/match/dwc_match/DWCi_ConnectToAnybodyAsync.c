#include <nitro/types.h>

typedef struct {
    u32 unk0;
    void *obj;
    u32 unk8;
    char *str;          /* 0x0c */
} UnkStruct93_021205fc;

extern UnkStruct93_021205fc sMatchState_dwc_match;
extern char data_0210ebe4[];

void DWC_Free(u32 heap, void *p, u32 c);
s32 DWCi_GetDefaultMatchFilter(char *buf, s32 a, u32 b, u32 c, u32 d);
u32 strlen(const char *s);
void *DWC_Alloc(u32 heap, u32 size);
void DWCi_StopMatchingWithError(s32 err, s32 code);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void DWCi_InitMatching(u32 a, u32 b, u32 c, u32 d);
u8 *DWCi_GetMatchCnt(void);
#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
void DWCi_SetAttemptCallback(u32 a, u32 b, u32 c);
void DWCi_SetMatchStatus(s32 v);
u32 ServerBrowserNew(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, void (*cb)(void), u32 h);
void DWCi_SBCallback(void);
BOOL DWCi_HandleSBError(u32 v);
void DWCi_SetMatchGPStatus(s32 v);
BOOL DWCi_QR2Startup(u32 v);
void qr2_send_statechanged(u32 p);
u32 DWCi_UpdateServerBrowserAsync(u32 v);

#pragma thumb on
void DWCi_ConnectToAnybodyAsync(u32 a0, u32 a1, const char *str, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11)
{
    char buf[0x100];
    s32 n;

    if (sMatchState_dwc_match.str != 0) {
        DWC_Free(4, sMatchState_dwc_match.str, 0);
        sMatchState_dwc_match.str = 0;
    }
    if (str != 0) {
        n = DWCi_GetDefaultMatchFilter(buf, -1, 0x20, 3, 3);
        n = sizeof(buf) - n - strlen(data_0210ebe4);
        sMatchState_dwc_match.str = DWC_Alloc(4, n);
        if (sMatchState_dwc_match.str == 0) {
            DWCi_StopMatchingWithError(9, -0x13881);
            return;
        }
        MI_CpuCopy8(str, sMatchState_dwc_match.str, n);
        sMatchState_dwc_match.str[n - 1] = 0;
    }
    DWCi_InitMatching(0, a1, a3, a4);
    F32(0x778) = a5;
    F32(0x77c) = a6;
    F32(0x780) = a7;
    F32(0x784) = a8;
    F32(0x7b0) = a0;
    DWCi_SetAttemptCallback(a9, a10, a11);
    DWCi_SetMatchStatus(0x16);
    if (F32(0x5e0) == 0) {
        F32(0x5e0) = ServerBrowserNew(F32(0x684), F32(0x684), F32(0x688), 0, 0x14, 1, 0, DWCi_SBCallback, 0);
    }
    if (F32(0x5e0) == 0 && DWCi_HandleSBError(5) != 0) {
        return;
    }
    DWCi_SetMatchGPStatus(3);
    if (F32(0x10) == 0) {
        if (DWCi_QR2Startup(F32(0x678)) != 0) {
            return;
        }
    } else {
        qr2_send_statechanged(F32(0x10));
    }
    if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32(0x678))) != 0) {
        return;
    }
}
#pragma thumb reset
