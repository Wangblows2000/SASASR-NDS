#include <nitro/types.h>
#include "libs/DWC/auth/dwc_netcheck.h"
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/DWC/auth/dwc_auth_items.h"
#include "libs/DWC/auth/dwc_http.h"
#include "libs/DWC/auth/dwc_naslogin.h"
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/CPS/network.h"

typedef struct Info_02072fc0 Info_02072fc0;
typedef struct ThreadInfo_02072fc0 ThreadInfo_02072fc0;
typedef struct W24Mod2 W24Mod2;

struct W24Mod2 {
    u8 *obj;
    u8 *ctx;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
};

struct Info_02072fc0 {
    u64 f0[2];
    u16 f10;
    u16 f12;
};

struct ThreadInfo_02072fc0 {
    s32 f0;
    void *cur;
};

/* Second module (0x02072dd8..): sNetcheck_dwc_netcheck = { 0x1c50-byte session object,
 * 0x11f4-byte context, ... }. Context holds the allocator config at +0x1108. */

#pragma thumb on

s32 DWC_Netcheck_Create(W24Cfg *cfg) {
    W24AllocFn alloc = cfg->alloc;
    if ((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx != NULL) {
        return 4;
    }
    (*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx = alloc(0, 0x11f4);
    if ((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx == NULL) {
        return 4;
    }
    MI_CpuFill8((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx, 0, 0x11f4);
    *(u32 *)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x1004) = 0xfffe7961;
    *(W24Cfg *)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x1108) = *cfg;
    if ((*(W24Mod2 *)&sNetcheck_dwc_netcheck).obj != NULL) {
        return 4;
    }
    (*(W24Mod2 *)&sNetcheck_dwc_netcheck).obj = alloc(0, 0x1c50);
    if ((*(W24Mod2 *)&sNetcheck_dwc_netcheck).obj == NULL) {
        return 4;
    }
    (*(W24Mod2 *)&sNetcheck_dwc_netcheck).f14 = 0;
    OS_InitMutex((OSMutex *)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x11dc));
    DWCi_Netcheck_StartThread();
    return 0;
}

#pragma thumb reset

/* Second module (0x02072dd8..): sNetcheck_dwc_netcheck = { 0x1c50-byte session object,
 * 0x11f4-byte context, ... }. Context holds the allocator config at +0x1108. */

#pragma thumb on

void DWC_Netcheck_Destroy(void) {
    W24FreeFn fr = ((W24Cfg *)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x1108))->free;
    if ((*(W24Mod2 *)&sNetcheck_dwc_netcheck).obj != NULL) {
        DWC_Http_Destroy((*(W24Mod2 *)&sNetcheck_dwc_netcheck).obj);
        fr(0, (*(W24Mod2 *)&sNetcheck_dwc_netcheck).obj, 0);
        (*(W24Mod2 *)&sNetcheck_dwc_netcheck).obj = NULL;
    }
    DWC_Auth_Destroy();
    if ((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx != NULL) {
        if (*(void **)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x1114) != NULL) {
            fr(0, *(void **)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x1114), 0);
            *(void **)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x1114) = NULL;
        }
        if (*(void **)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x1118) != NULL) {
            fr(0, *(void **)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x1118), 0);
            *(void **)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x1118) = NULL;
        }
        fr(0, (*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx, 0);
        (*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx = NULL;
    }
}

#pragma thumb reset

/* Second module (0x02072dd8..): sNetcheck_dwc_netcheck = { 0x1c50-byte session object,
 * 0x11f4-byte context, ... }. Context holds the allocator config at +0x1108. */

#pragma thumb on

void DWC_Netcheck_Abort(void) {
    if ((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx == NULL) {
        return;
    }
    if ((*(W24Mod2 *)&sNetcheck_dwc_netcheck).obj != NULL) {
        DWC_Http_Abort((*(W24Mod2 *)&sNetcheck_dwc_netcheck).obj);
    }
    DWC_Auth_Abort();
    if (*(u32 *)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x1188) != 0 && !OS_IsThreadTerminated((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x111c)) {
        OS_JoinThread((OSThread *)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x111c));
    }
    *(s32 *)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x1004) = -7;
}

s32 DWC_Netcheck_GetError(void) {
    OS_LockMutex((OSMutex *)(*(u32 *)((u8 *)((u8 *)&sNetcheck_dwc_netcheck) + 0x4) + 0x11dc));
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sNetcheck_dwc_netcheck) + 0x4) + 0x1000);
    ((s32 (*)())OS_UnlockMutex)((*(u32 *)((u8 *)((u8 *)&sNetcheck_dwc_netcheck) + 0x4) + 0x11dc), *(u32 *)((u8 *)((u8 *)&sNetcheck_dwc_netcheck) + 0x4));
    return t0;
}

s32 DWC_Netcheck_GetReturnCode(void) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sNetcheck_dwc_netcheck) + 0x4) + 0x1004);
}

#pragma thumb reset

/* Second module (0x02072dd8..): sNetcheck_dwc_netcheck = { 0x1c50-byte session object,
 * 0x11f4-byte context, ... }. Context holds the allocator config at +0x1108. */

#pragma thumb on

void DWCi_Netcheck_StartThread(void) {
    if (*(u32 *)((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x1188) == 0 || OS_IsThreadTerminated((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x111c)) {
        u8 *c = (*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx;
        OS_CreateThread((OSThread *)(c + 0x111c), DWCi_Netcheck_Thread, (u32)c, (u32)(c + 0x1000), 0x1000, 0x10);
        OS_WakeupThreadDirect((*(W24Mod2 *)&sNetcheck_dwc_netcheck).ctx + 0x111c);
    }
}

#pragma thumb reset

#pragma opt_common_subs off /* keeps urlLen, dataLen in their own stack slots */
#pragma thumb on

#define G sNetcheck_dwc_netcheck

static inline void Run(void) {
    DWC_Http_StartThread((u8 *)G.http, ((s32 (*)(void *))OS_GetThreadPriority)((*(ThreadInfo_02072fc0 *)&OSi_ThreadInfo).cur) - 1);
    if (G.http->thread.id != 0 && !((BOOL (*)(OSThread *))OS_IsThreadTerminated)(&G.http->thread)) {
        OS_JoinThread(&G.http->thread);
    }
}

static inline BOOL AddStr(const char *key, const char *str) {
    return ((BOOL (*)(Http_02072fc0 *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(G.http, key, str, strlen(str));
}

#define FAIL(n) { ((void (*)(Http_02072fc0 *))DWC_Http_Destroy)(G.http); DWCi_Netcheck_SetError(n); goto end; }

void DWCi_Netcheck_Thread(void *arg) {
    DWCAuthResult authRes;
    u8 info[0x94];
    Info_02072fc0 date;
    char num[4];
    AllocFn_02072fc0 alloc = G.ctx->alloc;
    FreeFn_02072fc0 free = G.ctx->free;
    char *loc;
    char *url = NULL;
    s32 urlLen;
    char *data = NULL;
    s32 dataLen;
    char *wait = NULL;
    s32 ms;
    char *p;
    s32 waitLen;
    s32 status;
    s32 code;

    for (;;) {
        G.cfg.url = kConntestServer_dwc_netcheck.url;
        G.cfg.f4 = 1;
        G.cfg.bufSize = 0x1000;
        G.cfg.alloc = alloc;
        G.cfg.free = free;
        G.cfg.timeout = 20000;
        G.ctx->result = -2;
        if (DWC_Http_Create((W60Obj_02072094 *)G.http, (DWCHttpParam *)&G.cfg)) FAIL(1);
        if (DWC_Http_FinishHeader((u8 *)G.http)) FAIL(1);
        Run();
        switch (G.http->res) {
        case 2:
            G.ctx->result = -1;
        default:
            FAIL(3);
        case 8:
            break;
        }
        if (DWC_Http_ParseResult((UnkCtx_02072b2c *)G.http, 0) != 1) FAIL(2);
        status = ((s32 (*)(const char *))atoi)(DWC_Http_GetResultItem((UnkStruct_02072cf4 *)G.http, data_0210c4b8));
        if ((*(s32 *)&errno) == 0x22) {
            DWCi_Netcheck_SetError(2);
            goto end;
        }
        switch (status) {
        case 200:
            G.fc = G.http->f112c;
            break;
        case 0x12e:
            G.f14 = 1;
            if (G.ctx->data != NULL) {
                G.ctx->result = -6;
                ((void (*)(Http_02072fc0 *))DWC_Http_Destroy)(G.http);
                G.cfg.url = (*(char * *)&gAuthHttpParam_dwc_auth);
                G.cfg.f4 = 0;
                G.cfg.bufSize = 0x200;
                G.cfg.alloc = alloc;
                G.cfg.free = free;
                G.cfg.timeout = 20000;
                if (((s32 (*)(const char *, const char *))strcmp)(G.cfg.url, data_0210c4c4) != 0) {
                    G.cfg.f14 = 1;
                }
                if (DWC_Http_Create((W60Obj_02072094 *)G.http, (DWCHttpParam *)&G.cfg)) FAIL(1);
                if (!((BOOL (*)(void *))DWCi_Auth_GetConsoleInfo)(info) || !DWCi_Auth_AddConsoleItems(G.http, info, 1)) FAIL(8);
                if (((BOOL (*)(Http_02072fc0 *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(G.http, data_0210c4e4, data_0210c4ec, 7) ||
                    AddStr(data_0210c4f4, G.ctx->data)) FAIL(8);
                free(0, G.ctx->data, 0);
                G.ctx->data = NULL;
                if (DWC_Http_FinishHeader((u8 *)G.http)) FAIL(1);
                Run();
                switch (G.http->res) {
                case 2:
                    G.ctx->result = -1;
                default:
                    FAIL(3);
                case 8:
                    FAIL(7);
                }
            }
            loc = G.http->body;
            if (loc == NULL) FAIL(2);
            G.ctx->url = alloc(0, strlen(loc) + 1);
            p = G.ctx->url;
            if (p == NULL) FAIL(4);
            strncpy(p, loc, strlen(loc) + 1);
            break;
        default:
            FAIL(10);
        }
        ((void (*)(Http_02072fc0 *))DWC_Http_Destroy)(G.http);
        ((void (*)(Info_02072fc0 *))DWCi_BM_GetWiFiInfo)(&date);
        if (date.f0[0] == 0) {
            G.ctx->result = -3;
            sAuthParam_dwc_netcheck.name[0] = 0;
            sAuthParam_dwc_netcheck.pass[0] = 0;
            sAuthParam_dwc_netcheck.alloc = G.ctx->alloc;
            sAuthParam_dwc_netcheck.free = G.ctx->free;
            if (DWC_Auth_Create((DWCAuthParam *)&sAuthParam_dwc_netcheck, (u32)G.http)) {
                DWCi_Netcheck_SetError(5);
                goto end;
            }
            DWC_Auth_Join();
            if (DWC_Auth_GetError() != 0x15) {
                if (DWC_Auth_GetError() == 9) {
                    G.ctx->result = -1;
                } else {
                    DWC_Auth_GetResult((s32 *)&authRes);
                    if (G.mode == 1 && (authRes.code == -23302 || DWC_Auth_GetError() == 11)) {
                        G.ctx->result = 0;
                        DWC_Auth_Destroy();
                        DWCi_Netcheck_SetError(11);
                        goto end;
                    }
                    G.ctx->result = authRes.code;
                }
                DWC_Auth_Destroy();
                DWCi_Netcheck_SetError(6);
                goto end;
            }
            DWC_Auth_Destroy();
        }
        if (status == 200) {
            G.ctx->result = 0;
            DWCi_Netcheck_SetError(11);
            goto end;
        }
        G.ctx->result = -4;
        G.cfg.url = (*(char * *)&gAuthHttpParam_dwc_auth);
        G.cfg.f4 = 0;
        G.cfg.bufSize = 0x1000;
        G.cfg.alloc = alloc;
        G.cfg.free = free;
        G.cfg.timeout = 40000;
        if (((s32 (*)(const char *, const char *))strcmp)(G.cfg.url, data_0210c4c4) != 0) {
            G.cfg.f14 = 1;
        }
        if (DWC_Http_Create((W60Obj_02072094 *)G.http, (DWCHttpParam *)&G.cfg)) FAIL(1);
        if (!((BOOL (*)(void *))DWCi_Auth_GetConsoleInfo)(info) || !DWCi_Auth_AddConsoleItems(G.http, info, 1)) FAIL(8);
        if (((BOOL (*)(Http_02072fc0 *, const char *, const void *, u32))DWC_Http_Add_PostBase64Item)(G.http, data_0210c4e4, data_0210c504, 5) ||
            AddStr(data_0210c50c, G.ctx->url)) FAIL(8);
        free(0, G.ctx->url, 0);
        G.ctx->url = NULL;
        if (DWC_Http_FinishHeader((u8 *)G.http)) FAIL(1);
        Run();
        switch (G.http->res) {
        case 3:
            ((void (*)(Http_02072fc0 *))DWC_Http_Destroy)(G.http);
            if (G.mode == 1) {
                G.ctx->result = 0;
                DWCi_Netcheck_SetError(11);
                goto end;
            }
            DWCi_Netcheck_SetError(3);
            goto end;
        case 2:
            G.ctx->result = -1;
        default:
            FAIL(3);
        case 8:
            break;
        }
        if (DWC_Http_ParseResult((UnkCtx_02072b2c *)G.http, 0) != 1) FAIL(2);
        status = ((s32 (*)(const char *))atoi)(DWC_Http_GetResultItem((UnkStruct_02072cf4 *)G.http, data_0210c4b8));
        if ((*(s32 *)&errno) == 0x22) FAIL(2);
        if (status != 200) {
            ((void (*)(Http_02072fc0 *))DWC_Http_Destroy)(G.http);
            if (G.mode == 1 && status == 0x12e) {
                G.ctx->result = 0;
                DWCi_Netcheck_SetError(11);
                goto end;
            }
            DWCi_Netcheck_SetError(2);
            goto end;
        }
        if (DWC_Http_GetBase64ResultItem((s32)G.http, (s32)data_0210c514, (s32)num, 4) <= 0) FAIL(9);
        code = ((s32 (*)(const char *))atoi)(num);
        if ((*(s32 *)&errno) == 0x22) FAIL(9);
        if (G.mode == 1 && code == 0x72) {
            G.ctx->result = 0;
            DWCi_Netcheck_SetError(11);
            goto end;
        }
        if (code >= 100) FAIL(6);
        urlLen = DWC_Http_GetBase64ResultItem((s32)G.http, (s32)data_0210c520, (s32)NULL, 0);
        if (urlLen <= 0) FAIL(9);
        dataLen = DWC_Http_GetBase64ResultItem((s32)G.http, (s32)data_0210c524, (s32)NULL, 0);
        if (dataLen <= 0) FAIL(9);
        waitLen = DWC_Http_GetBase64ResultItem((s32)G.http, (s32)data_0210c52c, (s32)NULL, 0);
        url = alloc(0, urlLen + 1);
        if (url == NULL) FAIL(4);
        data = alloc(0, dataLen + 1);
        if (data == NULL) FAIL(4);
        if (waitLen > 0) {
            wait = alloc(0, waitLen + 1);
            if (wait == NULL) FAIL(4);
        }
        urlLen = DWC_Http_GetBase64ResultItem((s32)G.http, (s32)data_0210c520, (s32)url, urlLen + 1);
        if (urlLen < 0) FAIL(9);
        url[urlLen] = 0;
        dataLen = DWC_Http_GetBase64ResultItem((s32)G.http, (s32)data_0210c524, (s32)data, dataLen + 1);
        if (dataLen < 0) FAIL(9);
        data[dataLen] = 0;
        ms = 0;
        if (waitLen > 0) {
            waitLen = DWC_Http_GetBase64ResultItem((s32)G.http, (s32)data_0210c52c, (s32)wait, waitLen + 1);
            if (waitLen < 0) FAIL(9);
            wait[waitLen] = 0;
            ms = ((s32 (*)(const char *))atoi)(wait);
            if ((*(s32 *)&errno) == 0x22) FAIL(9);
            ms *= 1000;
            if (ms > 180000) {
                ms = 180000;
            }
        }
        ((void (*)(Http_02072fc0 *))DWC_Http_Destroy)(G.http);
        G.ctx->result = -5;
        G.cfg.url = url;
        G.cfg.f4 = 0;
        G.cfg.bufSize = 0x1000;
        G.cfg.alloc = alloc;
        G.cfg.free = free;
        G.cfg.timeout = 120000;
        if (DWC_Http_Create((W60Obj_02072094 *)G.http, (DWCHttpParam *)&G.cfg)) FAIL(1);
        if (DWC_Http_Add_PostText((u8 *)G.http, data)) FAIL(8);
        if (DWC_Http_FinishHeader((u8 *)G.http)) FAIL(1);
        Run();
        switch (G.http->res) {
        case 2:
            G.ctx->result = -1;
        default:
            FAIL(3);
        case 8:
            break;
        }
        if (DWC_Http_ParseResult((UnkCtx_02072b2c *)G.http, 1) != 1) FAIL(2);
        loc = G.http->body;
        if (loc == NULL) FAIL(2);
        G.ctx->data = alloc(0, strlen(loc) + 1);
        p = G.ctx->data;
        if (p == NULL) FAIL(4);
        strncpy(p, loc, strlen(loc) + 1);
        ((void (*)(Http_02072fc0 *))DWC_Http_Destroy)(G.http);
        OS_Sleep(ms);
    }
end:
    if (url != NULL) {
        free(0, url, 0);
    }
    if (data != NULL) {
        free(0, data, 0);
    }
    if (wait != NULL) {
        free(0, wait, 0);
    }
}

#pragma opt_common_subs reset

void DWCi_Netcheck_SetError(s32 p0) {
    OS_LockMutex((OSMutex *)(*(u32 *)((u8 *)((u8 *)&sNetcheck_dwc_netcheck) + 0x4) + 0x11dc));
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sNetcheck_dwc_netcheck) + 0x4);
    *(u32 *)((u8 *)t0 + 0x1000) = p0;
    ((s32 (*)())OS_UnlockMutex)((*(u32 *)((u8 *)((u8 *)&sNetcheck_dwc_netcheck) + 0x4) + 0x11dc), t0);
}

#pragma thumb reset

