#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1be0];
    s32 f1be0;
    u8 pad1be4[0x6c];
    s32 f1c50;
    char url[0x101];
    u8 pad1d55[3];
    void *results;
    u32 f1d5c;
    s32 count;
} UnkCtx_02073870;

typedef struct {
    char *url;
    u32 f4;
    u32 f8;
    void *cb0;
    void *cb1;
    u32 f14;
    s32 timeout;
} UnkCfg_02073870;

typedef struct {
    u8 pad0[4];
    void *f4;
} UnkStruct_02129724;

extern UnkCtx_02073870 *sProf_dwc_prof;
extern char *gAuthHttpParam_dwc_auth;
extern char data_0210c590[];
extern char data_0210c598[];
extern s32 gIsHotspotRedirected_dwc_netcheck;
extern char data_0210c59c[];
extern char data_0210c5a4[];
extern char data_0210c5ac[];
extern char data_0210c5b8[];
extern char data_0210c5c0[];
extern char data_0210c5c8[];
extern UnkStruct_02129724 OSi_ThreadInfo;

u32 wcslen(const u16 *s);
u16 *wcscpy(u16 *dst, const u16 *src);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void *DWC_Alloc(u32 heap, u32 size);
void DWC_Free(u32 heap, void *p, u32 a);
char *strncpy(char *dst, const char *src, u32 n);
char *strstr(const char *s, const char *sub);
void DWCi_Prof_Alloc(void);
void DWCi_Prof_Free(void);
s32 DWC_Http_Create(UnkCtx_02073870 *ctx, UnkCfg_02073870 *cfg);
BOOL DWCi_Auth_GetConsoleInfo(void *info);
BOOL DWCi_Auth_AddConsoleItems(UnkCtx_02073870 *ctx, void *info, s32 mode);
s32 DWC_Http_Add_PostBase64Item(UnkCtx_02073870 *ctx, const char *key, const void *val, u32 len);
s32 DWC_Http_Add_PostText(UnkCtx_02073870 *ctx, const char *s);
s32 DWC_Http_FinishHeader(UnkCtx_02073870 *ctx);
s32 OS_GetThreadPriority(void *p);
void DWC_Http_StartThread(UnkCtx_02073870 *ctx, s32 n);
void DWC_Http_Destroy(UnkCtx_02073870 *ctx);

BOOL DWCi_CheckProfanityAsync(u16 **strs, s32 count, char *type, s32 timeout, void *results, u32 a5, char *region) {
    u8 info[0x94];
    UnkCfg_02073870 cfg;
    s32 total;
    u16 *buf = 0;
    char *p;
    s32 i;
    s32 pos;
    s32 end;

    if (strs == 0 || count <= 0 || count > 50 || results == 0 || a5 == 0) {
        return FALSE;
    }
    total = 0;
    for (i = 0; i < count; i++) {
        total += wcslen(strs[i]) + 1;
    }
    if (total - 1 <= 0 || total - 1 > 500) {
        return FALSE;
    }
    if (sProf_dwc_prof != 0) {
        return FALSE;
    }
    MI_CpuFill8(results, 0, count);
    sProf_dwc_prof = DWC_Alloc(0, sizeof(UnkCtx_02073870));
    if (sProf_dwc_prof == 0) {
        goto fail;
    }
    MI_CpuFill8(sProf_dwc_prof, 0, sizeof(UnkCtx_02073870));
    sProf_dwc_prof->f1c50 = 0;
    MI_CpuFill8(info, 0, sizeof(info));
    sProf_dwc_prof->results = results;
    sProf_dwc_prof->f1d5c = a5;
    sProf_dwc_prof->count = count;
    strncpy(sProf_dwc_prof->url, gAuthHttpParam_dwc_auth, 0x100);
    sProf_dwc_prof->url[0x100] = 0;
    p = strstr(sProf_dwc_prof->url, data_0210c590);
    if (p == 0) {
        goto fail;
    }
    MI_CpuCopy8(data_0210c598, p, 4);
    cfg.url = sProf_dwc_prof->url;
    cfg.f4 = 0;
    cfg.f8 = 0x400;
    cfg.cb0 = DWCi_Prof_Alloc;
    cfg.cb1 = DWCi_Prof_Free;
    cfg.f14 = 0;
    if (timeout <= 0) {
        cfg.timeout = 10000;
    } else {
        cfg.timeout = timeout;
    }
    if (DWC_Http_Create(sProf_dwc_prof, &cfg) != 0) {
        goto fail;
    }
    sProf_dwc_prof->f1c50 = 1;
    if (!DWCi_Auth_GetConsoleInfo(info)) {
        goto fail;
    }
    if (!DWCi_Auth_AddConsoleItems(sProf_dwc_prof, info, gIsHotspotRedirected_dwc_netcheck)) {
        goto fail;
    }
    if (DWC_Http_Add_PostBase64Item(sProf_dwc_prof, data_0210c59c, region, 1)) {
        goto fail;
    }
    if (DWC_Http_Add_PostBase64Item(sProf_dwc_prof, data_0210c5a4, data_0210c5ac, 8)) {
        goto fail;
    }
    if (type != 0 && DWC_Http_Add_PostBase64Item(sProf_dwc_prof, data_0210c5b8, type, 4)) {
        goto fail;
    }
    if (DWC_Http_Add_PostText(sProf_dwc_prof, data_0210c5c0)) {
        goto fail;
    }
    buf = DWC_Alloc(0, total * 2);
    if (buf == 0) {
        goto fail;
    }
    pos = 0;
    for (i = 0; i < count; i++) {
        wcscpy(buf + pos, strs[i]);
        end = pos + wcslen(strs[i]);
        if (end >= total - 1) {
            break;
        }
        buf[end] = 9;
        pos = end + 1;
    }
    if (DWC_Http_Add_PostBase64Item(sProf_dwc_prof, data_0210c5c8, buf, (total - 1) * 2)) {
        goto fail;
    }
    DWC_Free(0, buf, 0);
    buf = 0;
    if (DWC_Http_FinishHeader(sProf_dwc_prof)) {
        goto fail;
    }
    DWC_Http_StartThread(sProf_dwc_prof, OS_GetThreadPriority(OSi_ThreadInfo.f4) - 1);
    if (sProf_dwc_prof->f1be0 != 0) {
        return TRUE;
    }
fail:
    if (buf != 0) {
        DWC_Free(0, buf, 0);
    }
    if (sProf_dwc_prof != 0) {
        if (sProf_dwc_prof->f1c50 == 1) {
            DWC_Http_Destroy(sProf_dwc_prof);
        }
        DWC_Free(0, sProf_dwc_prof, 0);
        sProf_dwc_prof = 0;
    }
    return FALSE;
}

#pragma thumb reset
