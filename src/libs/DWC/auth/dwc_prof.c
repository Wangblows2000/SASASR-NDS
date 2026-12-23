#include <nitro/types.h>
#include "libs/DWC/auth/dwc_prof.h"
#include "libs/DWC/ac/ac_main.h"
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/DWC/auth/dwc_auth_items.h"
#include "libs/DWC/auth/dwc_http.h"
#include "libs/DWC/base/dwc_datetime.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/MSL/common/wstring.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/CPS/network.h"

typedef struct UnkCfg_02073870 UnkCfg_02073870;
typedef struct UnkCtx_02073c1c UnkCtx_02073c1c;
typedef struct UnkStruct_02129724_DWCi_CheckProfanityAsync UnkStruct_02129724_DWCi_CheckProfanityAsync;

struct UnkCfg_02073870 {
    char *url;
    u32 f4;
    u32 f8;
    void *cb0;
    void *cb1;
    u32 f14;
    s32 timeout;
};

struct UnkStruct_02129724_DWCi_CheckProfanityAsync {
    u8 pad0[4];
    void *f4;
};

struct UnkCtx_02073c1c {
    u8 pad0[0x1d58];
    s8 *results;
    s32 *hits;
    s32 count;
};

#pragma thumb on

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
    sProf_dwc_prof = ((void * (*)(u32, u32))DWC_Alloc)(0, sizeof(UnkCtx_02073870));
    if (sProf_dwc_prof == 0) {
        goto fail;
    }
    MI_CpuFill8(sProf_dwc_prof, 0, sizeof(UnkCtx_02073870));
    sProf_dwc_prof->f1c50 = 0;
    MI_CpuFill8(info, 0, sizeof(info));
    sProf_dwc_prof->results = results;
    sProf_dwc_prof->f1d5c = a5;
    sProf_dwc_prof->count = count;
    strncpy(sProf_dwc_prof->url, (*(char * *)&gAuthHttpParam_dwc_auth), 0x100);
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
    if (DWC_Http_Create((W60Obj_02072094 *)sProf_dwc_prof, (DWCHttpParam *)&cfg) != 0) {
        goto fail;
    }
    sProf_dwc_prof->f1c50 = 1;
    if (!((BOOL (*)(void *))DWCi_Auth_GetConsoleInfo)(info)) {
        goto fail;
    }
    if (!DWCi_Auth_AddConsoleItems(sProf_dwc_prof, info, gIsHotspotRedirected_dwc_netcheck)) {
        goto fail;
    }
    if (((s32 (*)(UnkCtx_02073870 *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(sProf_dwc_prof, data_0210c59c, region, 1)) {
        goto fail;
    }
    if (((s32 (*)(UnkCtx_02073870 *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(sProf_dwc_prof, data_0210c5a4, data_0210c5ac, 8)) {
        goto fail;
    }
    if (type != 0 && ((s32 (*)(UnkCtx_02073870 *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(sProf_dwc_prof, data_0210c5b8, type, 4)) {
        goto fail;
    }
    if (DWC_Http_Add_PostText((u8 *)sProf_dwc_prof, data_0210c5c0)) {
        goto fail;
    }
    buf = ((void * (*)(u32, u32))DWC_Alloc)(0, total * 2);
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
    if (((s32 (*)(UnkCtx_02073870 *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(sProf_dwc_prof, data_0210c5c8, buf, (total - 1) * 2)) {
        goto fail;
    }
    ((void (*)(u32, void *, u32))DWC_Free)(0, buf, 0);
    buf = 0;
    if (DWC_Http_FinishHeader((u8 *)sProf_dwc_prof)) {
        goto fail;
    }
    DWC_Http_StartThread((u8 *)sProf_dwc_prof, OS_GetThreadPriority((*(UnkStruct_02129724_DWCi_CheckProfanityAsync *)&OSi_ThreadInfo).f4) - 1);
    if (sProf_dwc_prof->f1be0 != 0) {
        return TRUE;
    }
fail:
    if (buf != 0) {
        ((void (*)(u32, void *, u32))DWC_Free)(0, buf, 0);
    }
    if (sProf_dwc_prof != 0) {
        if (sProf_dwc_prof->f1c50 == 1) {
            DWC_Http_Destroy((u8 *)sProf_dwc_prof);
        }
        ((void (*)(u32, void *, u32))DWC_Free)(0, sProf_dwc_prof, 0);
        sProf_dwc_prof = 0;
    }
    return FALSE;
}

void DWC_CheckProfanityExAsync(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 mode) {
    char ch;
    if (mode == 0x80) {
        ch = 'A';
    } else {
        ch = *(char *)0x02fffe0f;
    }
    DWCi_CheckProfanityAsync((u16 **)a, b, (char *)c, d, (void *)e, f, &ch);
}

s32 DWC_CheckProfanityProcess(void) {
    s32 ret;
    u32 v;
    if ((*(u8 * *)&sProf_dwc_prof) == NULL || *(u32 *)((*(u8 * *)&sProf_dwc_prof) + 0x1be0) == 0) {
        return 0;
    }
    if (OS_IsThreadTerminated((*(u8 * *)&sProf_dwc_prof) + 0x1b74) == 1) {
        v = DWC_AC_GetApType();
        if (v == 0xff || v > 99) {
            v = 99;
        }
        switch (*(u32 *)((*(u8 * *)&sProf_dwc_prof) + 0x1020)) {
        case 8:
            if (DWCi_Prof_ParseResult() == 0) {
                ret = 3;
                break;
            }
            ret = 2;
            break;
        case 2:
            DWCi_SetError(8, -52100 - (s32)v);
            ret = 3;
            break;
        case 3:
        case 4:
        case 6:
            DWCi_SetError(0x12, -33010);
            ret = 3;
            break;
        default:
            DWCi_SetError(0x12, -33030);
            ret = 3;
            break;
        }
    } else {
        return 1;
    }
    DWC_Http_Destroy((*(u8 * *)&sProf_dwc_prof));
    ((void (*)(u32, void *, u32))DWC_Free)(0, (*(u8 * *)&sProf_dwc_prof), 0);
    (*(u8 * *)&sProf_dwc_prof) = NULL;
    return ret;
}

BOOL DWCi_Prof_ParseResult(void) {
    UnkKeys_02073c1c keys;
    char buf[0x34];
    char num[4];
    BOOL found;
    u32 i;
    UnkCtx_02073c1c *ctx;
    char *s;
    s32 v;
    s32 n;
    s32 j;

    keys = kResultKeys_dwc_prof;
    found = FALSE;
    ctx = (*(UnkCtx_02073c1c * *)&sProf_dwc_prof);
    if (!DWC_Http_ParseResult((UnkCtx_02072b2c *)ctx, 0)) {
        goto fail;
    }
    if (DWC_Http_GetResultItem((UnkStruct_02072cf4 *)ctx, data_0210c5d0)) {
        ((void (*)(void))DWCi_SetServerDateTime)();
    }
    s = DWC_Http_GetResultItem((UnkStruct_02072cf4 *)ctx, data_0210c5d8);
    if (s == 0) {
        goto fail;
    }
    v = ((s32 (*)(const char *))atoi)(s);
    if (errno == 0x22 || v != 200) {
        goto fail;
    }
    if (((s32 (*)(UnkCtx_02073c1c *, const char *, char *, u32))DWC_Http_GetBase64ResultItem)(ctx, data_0210c5e4, num, 4) <= 0) {
        goto fail;
    }
    v = ((s32 (*)(const char *))atoi)(num);
    if (errno == 0x22) {
        goto fail;
    }
    if (v == 1 || (v >= 100 && v != 100)) {
        DWCi_SetError(0x11, -0x80e8 - v);
        return FALSE;
    }
    for (i = 0; i < 7; i++) {
        if (keys.k[i] != 0) {
            n = ((s32 (*)(UnkCtx_02073c1c *, const char *, char *, u32))DWC_Http_GetBase64ResultItem)(ctx, keys.k[i], buf, 0x33);
            if (n < 0) {
                goto fail;
            }
            if (n != 0) {
                found = TRUE;
                if (n < (*(UnkCtx_02073c1c * *)&sProf_dwc_prof)->count) {
                    goto fail;
                }
                for (j = 0; j < (*(UnkCtx_02073c1c * *)&sProf_dwc_prof)->count; j++) {
                    if (buf[j] == '1') {
                        (*(UnkCtx_02073c1c * *)&sProf_dwc_prof)->results[j] |= (s8)(1 << i);
                    }
                }
            }
        }
    }
    n = ((s32 (*)(UnkCtx_02073c1c *, const char *, char *, u32))DWC_Http_GetBase64ResultItem)(ctx, data_0210c5f0, buf, 0x33);
    if (n < 0) {
        goto fail;
    }
    if (n == 0) {
        goto fail;
    }
    if (n < (*(UnkCtx_02073c1c * *)&sProf_dwc_prof)->count) {
        goto fail;
    }
    *(*(UnkCtx_02073c1c * *)&sProf_dwc_prof)->hits = 0;
    for (j = 0; j < (*(UnkCtx_02073c1c * *)&sProf_dwc_prof)->count; j++) {
        if (buf[j] == '1') {
            (*(*(UnkCtx_02073c1c * *)&sProf_dwc_prof)->hits)++;
            if (found) {
                (*(UnkCtx_02073c1c * *)&sProf_dwc_prof)->results[j] |= ~0x7f;
            } else {
                (*(UnkCtx_02073c1c * *)&sProf_dwc_prof)->results[j] = 1;
            }
        }
    }
    return TRUE;
fail:
    DWCi_SetError(0x11, -0x80fc);
    return FALSE;
}

void DWCi_Prof_Alloc(void) {
    ((s32 (*)())DWC_Alloc)(0);
}

void DWCi_Prof_Free(void) {
    ((s32 (*)())DWC_Free)(0);
}

#pragma thumb reset

