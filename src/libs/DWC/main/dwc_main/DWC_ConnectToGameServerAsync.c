#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 type;
    char str[0x100];
    char str2[0x10c];
} UnkInfo_02091548;

extern u8 data_0210ebc8[];
extern u8 data_0210ebcc[];
BOOL DWCi_IsError(void);
void DWCi_SetError(s32, s32);
void DWCi_InitConnectionList(void);
void DWCi_ChangeState(s32);
void DWCi_SetMatchType(u32);
s32 DWCi_GetProfileIDFromList(s32);
BOOL gpIsBuddy(void *, s32);
void gpGetBuddyIndex(void *, s32, s32 *);
void gpGetBuddyStatus(void *, s32, UnkInfo_02091548 *);
u8 DWCi_IsBuddyStatusLocked(UnkInfo_02091548 *);
s32 DWC_GetCommonValueString(const void *key, char *buf, const void *src, s32 n);
s32 strtoul(const char *s, char **end, s32 base);
void DWCi_ConnectToGameServerAsync(u32, s32, void *, u32, u32, u32, u32, u32, u32);
void DWCi_MatchedCallback(void);
void DWCi_SetMatchGPStatus(u32);

BOOL DWC_ConnectToGameServerAsync(u32 a0, s32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4) {
    UnkInfo_02091548 info;
    s32 handle = -1;
    char buf[4];
    s32 id;
    u8 v;
    u8 w;
    if (DWCi_IsError() || sWork_dwc_main.p->state != 3) {
        return FALSE;
    }
    DWCi_InitConnectionList();
    sWork_dwc_main.p->unk80 = a2;
    sWork_dwc_main.p->unk84 = a3;
    DWCi_ChangeState(4);
    id = DWCi_GetProfileIDFromList(a1);
    if (id == 0 || !gpIsBuddy((u8 *)sWork_dwc_main.p + 0x1c, id)) {
        id = 0xb;
        goto fail;
    }
    gpGetBuddyIndex((u8 *)sWork_dwc_main.p + 0x1c, id, &handle);
    gpGetBuddyStatus((u8 *)sWork_dwc_main.p + 0x1c, handle, &info);
    if (info.type != 6) {
        id = 0xb;
        goto fail;
    }
    buf[0] = '0';
    if (DWCi_IsBuddyStatusLocked(&info)) {
        id = 0x14;
        goto fail;
    }
    DWC_GetCommonValueString(data_0210ebc8, buf, info.str, 0x2f);
    v = (u8)strtoul(buf, NULL, 10);
    DWC_GetCommonValueString(data_0210ebcc, buf, info.str, 0x2f);
    w = (u8)strtoul(buf, NULL, 10);
    if (w == v) {
        id = 0xc;
        goto fail;
    }
    DWCi_SetMatchType(3);
    DWCi_ConnectToGameServerAsync(a0, id, DWCi_MatchedCallback, 0, s0, s1, s2, s3, s4);
    return TRUE;
fail:
    DWCi_SetError(id, 0);
    ((void (*)(s32, u32, u32, u32, u32, u32))sWork_dwc_main.p->unk80)(id, 0, 1, 0, 0, sWork_dwc_main.p->unk84);
    if (sWork_dwc_main.p != NULL && sWork_dwc_main.p->state == 4) {
        DWCi_ChangeState(3);
        DWCi_SetMatchGPStatus(1);
    }
    return TRUE;
}

#pragma thumb reset
