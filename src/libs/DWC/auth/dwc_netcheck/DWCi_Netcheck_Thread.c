#include <nitro/types.h>

#pragma opt_common_subs off /* keeps urlLen, dataLen in their own stack slots */
#pragma thumb on

typedef void *(*AllocFn_02072fc0)(u32 heap, u32 size);
typedef void (*FreeFn_02072fc0)(u32 heap, void *p, u32 size);

typedef struct {
    u8 pad0[0x1000];
    s32 state;              /* 0x1000 */
    s32 result;             /* 0x1004 */
    u8 pad1008[0x100];
    AllocFn_02072fc0 alloc; /* 0x1108 */
    FreeFn_02072fc0 free;   /* 0x110c */
    s32 f1110;
    char *url;              /* 0x1114 */
    char *data;             /* 0x1118 */
} Ctx_02072fc0;

typedef struct {
    u8 state[0x64];
    s32 unk64;
    u8 pad68[4];
    s32 id;                 /* 0x6c */
    u8 pad70[0x50];
} Thread_02072fc0;

typedef struct {
    u8 pad0[0x1020];
    s32 res;                /* 0x1020 */
    u8 pad1024[0x108];
    s32 f112c;              /* 0x112c */
    u8 pad1130[0x1a44 - 0x1130];
    char *body;             /* 0x1a44 */
    u8 pad1a48[0x1b74 - 0x1a48];
    Thread_02072fc0 thread; /* 0x1b74 */
} Http_02072fc0;

typedef struct {
    char *url;
    s32 f4;
    s32 bufSize;
    AllocFn_02072fc0 alloc;
    FreeFn_02072fc0 free;
    s32 f14;
    s32 timeout;
} HttpCfg_02072fc0;

typedef struct {
    u16 name[0x1a];
    char pass[0xc];
    AllocFn_02072fc0 alloc;
    FreeFn_02072fc0 free;
} AuthCfg_02072fc0;

typedef struct {
    s32 error;
    u8 pad4[0x1c0];
} AuthResult_02072fc0;

typedef struct {
    u64 f0[2];
    u16 f10;
    u16 f12;
} Info_02072fc0;

typedef struct {
    Http_02072fc0 *http;    /* 0x00 */
    Ctx_02072fc0 *ctx;      /* 0x04 */
    s32 f8;
    s32 fc;                 /* 0x0c */
    s32 mode;               /* 0x10 */
    s32 f14;                /* 0x14 */
    u8 pad18[0x18];
    HttpCfg_02072fc0 cfg;   /* 0x30 */
} Work_02072fc0;

typedef struct {
    s32 f0;
    char *url;
} TestUrl_02072fc0;

typedef struct {
    s32 f0;
    void *cur;
} ThreadInfo_02072fc0;

extern Work_02072fc0 sNetcheck_dwc_netcheck;
extern AuthCfg_02072fc0 sAuthParam_dwc_netcheck;
extern TestUrl_02072fc0 kConntestServer_dwc_netcheck;
extern char *gAuthHttpParam_dwc_auth;
extern ThreadInfo_02072fc0 OSi_ThreadInfo;
extern s32 errno;
extern char data_0210c4b8[];
extern char data_0210c4c4[];
extern char data_0210c4e4[];
extern char data_0210c4ec[];
extern char data_0210c4f4[];
extern char data_0210c504[];
extern char data_0210c50c[];
extern char data_0210c514[];
extern char data_0210c520[];
extern char data_0210c524[];
extern char data_0210c52c[];

s32 DWC_Http_Create(Http_02072fc0 *o, HttpCfg_02072fc0 *cfg);
BOOL DWC_Http_FinishHeader(Http_02072fc0 *o);
void DWC_Http_StartThread(Http_02072fc0 *o, s32 prio);
void DWC_Http_Destroy(Http_02072fc0 *o);
BOOL DWC_Http_ParseResult(Http_02072fc0 *o, s32 mode);
char *DWC_Http_GetResultItem(Http_02072fc0 *o, const char *key);
s32 DWC_Http_GetBase64ResultItem(Http_02072fc0 *o, const char *key, char *buf, u32 n);
BOOL DWCi_Auth_GetConsoleInfo(void *info);
BOOL DWCi_Auth_AddConsoleItems(Http_02072fc0 *o, void *info, s32 mode);
BOOL DWC_Http_Add_PostBase64Item(Http_02072fc0 *o, const char *key, const void *val, u32 len);
BOOL DWC_Http_Add_PostText(Http_02072fc0 *o, const char *s);
void DWCi_Netcheck_SetError(s32 state);
void DWCi_BM_GetWiFiInfo(Info_02072fc0 *p);
s32 DWC_Auth_Create(AuthCfg_02072fc0 *cfg, Http_02072fc0 *o);
void DWC_Auth_Join(void);
s32 DWC_Auth_GetError(void);
void DWC_Auth_GetResult(AuthResult_02072fc0 *out);
void DWC_Auth_Destroy(void);
s32 OS_GetThreadPriority(void *t);
void OS_Sleep(u32 ms);
BOOL OS_IsThreadTerminated(Thread_02072fc0 *t);
void OS_JoinThread(Thread_02072fc0 *t);
s32 atoi(const char *s);
s32 strcmp(const char *a, const char *b);
u32 strlen(const char *s);
char *strncpy(char *dst, const char *src, u32 n);

#define G sNetcheck_dwc_netcheck

static inline void Run(void) {
    DWC_Http_StartThread(G.http, OS_GetThreadPriority(OSi_ThreadInfo.cur) - 1);
    if (G.http->thread.id != 0 && !OS_IsThreadTerminated(&G.http->thread)) {
        OS_JoinThread(&G.http->thread);
    }
}

static inline BOOL AddStr(const char *key, const char *str) {
    return DWC_Http_Add_PostBase64Item(G.http, key, str, strlen(str));
}

#define FAIL(n) { DWC_Http_Destroy(G.http); DWCi_Netcheck_SetError(n); goto end; }

void DWCi_Netcheck_Thread(void *arg) {
    AuthResult_02072fc0 authRes;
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
        if (DWC_Http_Create(G.http, &G.cfg)) FAIL(1);
        if (DWC_Http_FinishHeader(G.http)) FAIL(1);
        Run();
        switch (G.http->res) {
        case 2:
            G.ctx->result = -1;
        default:
            FAIL(3);
        case 8:
            break;
        }
        if (DWC_Http_ParseResult(G.http, 0) != 1) FAIL(2);
        status = atoi(DWC_Http_GetResultItem(G.http, data_0210c4b8));
        if (errno == 0x22) {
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
                DWC_Http_Destroy(G.http);
                G.cfg.url = gAuthHttpParam_dwc_auth;
                G.cfg.f4 = 0;
                G.cfg.bufSize = 0x200;
                G.cfg.alloc = alloc;
                G.cfg.free = free;
                G.cfg.timeout = 20000;
                if (strcmp(G.cfg.url, data_0210c4c4) != 0) {
                    G.cfg.f14 = 1;
                }
                if (DWC_Http_Create(G.http, &G.cfg)) FAIL(1);
                if (!DWCi_Auth_GetConsoleInfo(info) || !DWCi_Auth_AddConsoleItems(G.http, info, 1)) FAIL(8);
                if (DWC_Http_Add_PostBase64Item(G.http, data_0210c4e4, data_0210c4ec, 7) ||
                    AddStr(data_0210c4f4, G.ctx->data)) FAIL(8);
                free(0, G.ctx->data, 0);
                G.ctx->data = NULL;
                if (DWC_Http_FinishHeader(G.http)) FAIL(1);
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
        DWC_Http_Destroy(G.http);
        DWCi_BM_GetWiFiInfo(&date);
        if (date.f0[0] == 0) {
            G.ctx->result = -3;
            sAuthParam_dwc_netcheck.name[0] = 0;
            sAuthParam_dwc_netcheck.pass[0] = 0;
            sAuthParam_dwc_netcheck.alloc = G.ctx->alloc;
            sAuthParam_dwc_netcheck.free = G.ctx->free;
            if (DWC_Auth_Create(&sAuthParam_dwc_netcheck, G.http)) {
                DWCi_Netcheck_SetError(5);
                goto end;
            }
            DWC_Auth_Join();
            if (DWC_Auth_GetError() != 0x15) {
                if (DWC_Auth_GetError() == 9) {
                    G.ctx->result = -1;
                } else {
                    DWC_Auth_GetResult(&authRes);
                    if (G.mode == 1 && (authRes.error == -23302 || DWC_Auth_GetError() == 11)) {
                        G.ctx->result = 0;
                        DWC_Auth_Destroy();
                        DWCi_Netcheck_SetError(11);
                        goto end;
                    }
                    G.ctx->result = authRes.error;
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
        G.cfg.url = gAuthHttpParam_dwc_auth;
        G.cfg.f4 = 0;
        G.cfg.bufSize = 0x1000;
        G.cfg.alloc = alloc;
        G.cfg.free = free;
        G.cfg.timeout = 40000;
        if (strcmp(G.cfg.url, data_0210c4c4) != 0) {
            G.cfg.f14 = 1;
        }
        if (DWC_Http_Create(G.http, &G.cfg)) FAIL(1);
        if (!DWCi_Auth_GetConsoleInfo(info) || !DWCi_Auth_AddConsoleItems(G.http, info, 1)) FAIL(8);
        if (DWC_Http_Add_PostBase64Item(G.http, data_0210c4e4, data_0210c504, 5) ||
            AddStr(data_0210c50c, G.ctx->url)) FAIL(8);
        free(0, G.ctx->url, 0);
        G.ctx->url = NULL;
        if (DWC_Http_FinishHeader(G.http)) FAIL(1);
        Run();
        switch (G.http->res) {
        case 3:
            DWC_Http_Destroy(G.http);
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
        if (DWC_Http_ParseResult(G.http, 0) != 1) FAIL(2);
        status = atoi(DWC_Http_GetResultItem(G.http, data_0210c4b8));
        if (errno == 0x22) FAIL(2);
        if (status != 200) {
            DWC_Http_Destroy(G.http);
            if (G.mode == 1 && status == 0x12e) {
                G.ctx->result = 0;
                DWCi_Netcheck_SetError(11);
                goto end;
            }
            DWCi_Netcheck_SetError(2);
            goto end;
        }
        if (DWC_Http_GetBase64ResultItem(G.http, data_0210c514, num, 4) <= 0) FAIL(9);
        code = atoi(num);
        if (errno == 0x22) FAIL(9);
        if (G.mode == 1 && code == 0x72) {
            G.ctx->result = 0;
            DWCi_Netcheck_SetError(11);
            goto end;
        }
        if (code >= 100) FAIL(6);
        urlLen = DWC_Http_GetBase64ResultItem(G.http, data_0210c520, NULL, 0);
        if (urlLen <= 0) FAIL(9);
        dataLen = DWC_Http_GetBase64ResultItem(G.http, data_0210c524, NULL, 0);
        if (dataLen <= 0) FAIL(9);
        waitLen = DWC_Http_GetBase64ResultItem(G.http, data_0210c52c, NULL, 0);
        url = alloc(0, urlLen + 1);
        if (url == NULL) FAIL(4);
        data = alloc(0, dataLen + 1);
        if (data == NULL) FAIL(4);
        if (waitLen > 0) {
            wait = alloc(0, waitLen + 1);
            if (wait == NULL) FAIL(4);
        }
        urlLen = DWC_Http_GetBase64ResultItem(G.http, data_0210c520, url, urlLen + 1);
        if (urlLen < 0) FAIL(9);
        url[urlLen] = 0;
        dataLen = DWC_Http_GetBase64ResultItem(G.http, data_0210c524, data, dataLen + 1);
        if (dataLen < 0) FAIL(9);
        data[dataLen] = 0;
        ms = 0;
        if (waitLen > 0) {
            waitLen = DWC_Http_GetBase64ResultItem(G.http, data_0210c52c, wait, waitLen + 1);
            if (waitLen < 0) FAIL(9);
            wait[waitLen] = 0;
            ms = atoi(wait);
            if (errno == 0x22) FAIL(9);
            ms *= 1000;
            if (ms > 180000) {
                ms = 180000;
            }
        }
        DWC_Http_Destroy(G.http);
        G.ctx->result = -5;
        G.cfg.url = url;
        G.cfg.f4 = 0;
        G.cfg.bufSize = 0x1000;
        G.cfg.alloc = alloc;
        G.cfg.free = free;
        G.cfg.timeout = 120000;
        if (DWC_Http_Create(G.http, &G.cfg)) FAIL(1);
        if (DWC_Http_Add_PostText(G.http, data)) FAIL(8);
        if (DWC_Http_FinishHeader(G.http)) FAIL(1);
        Run();
        switch (G.http->res) {
        case 2:
            G.ctx->result = -1;
        default:
            FAIL(3);
        case 8:
            break;
        }
        if (DWC_Http_ParseResult(G.http, 1) != 1) FAIL(2);
        loc = G.http->body;
        if (loc == NULL) FAIL(2);
        G.ctx->data = alloc(0, strlen(loc) + 1);
        p = G.ctx->data;
        if (p == NULL) FAIL(4);
        strncpy(p, loc, strlen(loc) + 1);
        DWC_Http_Destroy(G.http);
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
#pragma thumb reset
