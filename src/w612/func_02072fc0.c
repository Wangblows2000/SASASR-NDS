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

extern Work_02072fc0 data_0211dc5c;
extern AuthCfg_02072fc0 data_0211dca8;
extern TestUrl_02072fc0 data_0210c48c;
extern char *data_0210c0c4;
extern ThreadInfo_02072fc0 data_02129724;
extern s32 data_0212ce24;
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

s32 func_02072094(Http_02072fc0 *o, HttpCfg_02072fc0 *cfg);
BOOL func_0207215c(Http_02072fc0 *o);
void func_020721c8(Http_02072fc0 *o, s32 prio);
void func_02072610(Http_02072fc0 *o);
BOOL func_02072b2c(Http_02072fc0 *o, s32 mode);
char *func_02072cf4(Http_02072fc0 *o, const char *key);
s32 func_02072d2c(Http_02072fc0 *o, const char *key, char *buf, u32 n);
BOOL func_02071c54(void *info);
BOOL func_02071e30(Http_02072fc0 *o, void *info, s32 mode);
BOOL func_020727a4(Http_02072fc0 *o, const char *key, const void *val, u32 len);
BOOL func_02072858(Http_02072fc0 *o, const char *s);
void func_02073844(s32 state);
void func_02073dec(Info_02072fc0 *p);
s32 func_0207112c(AuthCfg_02072fc0 *cfg, Http_02072fc0 *o);
void func_020712e0(void);
s32 func_02071310(void);
void func_02071344(AuthResult_02072fc0 *out);
void func_020712a8(void);
s32 func_020d6ec4(void *t);
void func_020d6ec8(u32 ms);
BOOL func_020d6d1c(Thread_02072fc0 *t);
void func_020d6cf4(Thread_02072fc0 *t);
s32 func_020e49ac(const char *s);
s32 func_020e3870(const char *a, const char *b);
u32 func_020e378c(const char *s);
char *func_020e3818(char *dst, const char *src, u32 n);

#define G data_0211dc5c

static inline void Run(void) {
    func_020721c8(G.http, func_020d6ec4(data_02129724.cur) - 1);
    if (G.http->thread.id != 0 && !func_020d6d1c(&G.http->thread)) {
        func_020d6cf4(&G.http->thread);
    }
}

static inline BOOL AddStr(const char *key, const char *str) {
    return func_020727a4(G.http, key, str, func_020e378c(str));
}

#define FAIL(n) { func_02072610(G.http); func_02073844(n); goto end; }

void func_02072fc0(void *arg) {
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
        G.cfg.url = data_0210c48c.url;
        G.cfg.f4 = 1;
        G.cfg.bufSize = 0x1000;
        G.cfg.alloc = alloc;
        G.cfg.free = free;
        G.cfg.timeout = 20000;
        G.ctx->result = -2;
        if (func_02072094(G.http, &G.cfg)) FAIL(1);
        if (func_0207215c(G.http)) FAIL(1);
        Run();
        switch (G.http->res) {
        case 2:
            G.ctx->result = -1;
        default:
            FAIL(3);
        case 8:
            break;
        }
        if (func_02072b2c(G.http, 0) != 1) FAIL(2);
        status = func_020e49ac(func_02072cf4(G.http, data_0210c4b8));
        if (data_0212ce24 == 0x22) {
            func_02073844(2);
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
                func_02072610(G.http);
                G.cfg.url = data_0210c0c4;
                G.cfg.f4 = 0;
                G.cfg.bufSize = 0x200;
                G.cfg.alloc = alloc;
                G.cfg.free = free;
                G.cfg.timeout = 20000;
                if (func_020e3870(G.cfg.url, data_0210c4c4) != 0) {
                    G.cfg.f14 = 1;
                }
                if (func_02072094(G.http, &G.cfg)) FAIL(1);
                if (!func_02071c54(info) || !func_02071e30(G.http, info, 1)) FAIL(8);
                if (func_020727a4(G.http, data_0210c4e4, data_0210c4ec, 7) ||
                    AddStr(data_0210c4f4, G.ctx->data)) FAIL(8);
                free(0, G.ctx->data, 0);
                G.ctx->data = NULL;
                if (func_0207215c(G.http)) FAIL(1);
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
            G.ctx->url = alloc(0, func_020e378c(loc) + 1);
            p = G.ctx->url;
            if (p == NULL) FAIL(4);
            func_020e3818(p, loc, func_020e378c(loc) + 1);
            break;
        default:
            FAIL(10);
        }
        func_02072610(G.http);
        func_02073dec(&date);
        if (date.f0[0] == 0) {
            G.ctx->result = -3;
            data_0211dca8.name[0] = 0;
            data_0211dca8.pass[0] = 0;
            data_0211dca8.alloc = G.ctx->alloc;
            data_0211dca8.free = G.ctx->free;
            if (func_0207112c(&data_0211dca8, G.http)) {
                func_02073844(5);
                goto end;
            }
            func_020712e0();
            if (func_02071310() != 0x15) {
                if (func_02071310() == 9) {
                    G.ctx->result = -1;
                } else {
                    func_02071344(&authRes);
                    if (G.mode == 1 && (authRes.error == -23302 || func_02071310() == 11)) {
                        G.ctx->result = 0;
                        func_020712a8();
                        func_02073844(11);
                        goto end;
                    }
                    G.ctx->result = authRes.error;
                }
                func_020712a8();
                func_02073844(6);
                goto end;
            }
            func_020712a8();
        }
        if (status == 200) {
            G.ctx->result = 0;
            func_02073844(11);
            goto end;
        }
        G.ctx->result = -4;
        G.cfg.url = data_0210c0c4;
        G.cfg.f4 = 0;
        G.cfg.bufSize = 0x1000;
        G.cfg.alloc = alloc;
        G.cfg.free = free;
        G.cfg.timeout = 40000;
        if (func_020e3870(G.cfg.url, data_0210c4c4) != 0) {
            G.cfg.f14 = 1;
        }
        if (func_02072094(G.http, &G.cfg)) FAIL(1);
        if (!func_02071c54(info) || !func_02071e30(G.http, info, 1)) FAIL(8);
        if (func_020727a4(G.http, data_0210c4e4, data_0210c504, 5) ||
            AddStr(data_0210c50c, G.ctx->url)) FAIL(8);
        free(0, G.ctx->url, 0);
        G.ctx->url = NULL;
        if (func_0207215c(G.http)) FAIL(1);
        Run();
        switch (G.http->res) {
        case 3:
            func_02072610(G.http);
            if (G.mode == 1) {
                G.ctx->result = 0;
                func_02073844(11);
                goto end;
            }
            func_02073844(3);
            goto end;
        case 2:
            G.ctx->result = -1;
        default:
            FAIL(3);
        case 8:
            break;
        }
        if (func_02072b2c(G.http, 0) != 1) FAIL(2);
        status = func_020e49ac(func_02072cf4(G.http, data_0210c4b8));
        if (data_0212ce24 == 0x22) FAIL(2);
        if (status != 200) {
            func_02072610(G.http);
            if (G.mode == 1 && status == 0x12e) {
                G.ctx->result = 0;
                func_02073844(11);
                goto end;
            }
            func_02073844(2);
            goto end;
        }
        if (func_02072d2c(G.http, data_0210c514, num, 4) <= 0) FAIL(9);
        code = func_020e49ac(num);
        if (data_0212ce24 == 0x22) FAIL(9);
        if (G.mode == 1 && code == 0x72) {
            G.ctx->result = 0;
            func_02073844(11);
            goto end;
        }
        if (code >= 100) FAIL(6);
        urlLen = func_02072d2c(G.http, data_0210c520, NULL, 0);
        if (urlLen <= 0) FAIL(9);
        dataLen = func_02072d2c(G.http, data_0210c524, NULL, 0);
        if (dataLen <= 0) FAIL(9);
        waitLen = func_02072d2c(G.http, data_0210c52c, NULL, 0);
        url = alloc(0, urlLen + 1);
        if (url == NULL) FAIL(4);
        data = alloc(0, dataLen + 1);
        if (data == NULL) FAIL(4);
        if (waitLen > 0) {
            wait = alloc(0, waitLen + 1);
            if (wait == NULL) FAIL(4);
        }
        urlLen = func_02072d2c(G.http, data_0210c520, url, urlLen + 1);
        if (urlLen < 0) FAIL(9);
        url[urlLen] = 0;
        dataLen = func_02072d2c(G.http, data_0210c524, data, dataLen + 1);
        if (dataLen < 0) FAIL(9);
        data[dataLen] = 0;
        ms = 0;
        if (waitLen > 0) {
            waitLen = func_02072d2c(G.http, data_0210c52c, wait, waitLen + 1);
            if (waitLen < 0) FAIL(9);
            wait[waitLen] = 0;
            ms = func_020e49ac(wait);
            if (data_0212ce24 == 0x22) FAIL(9);
            ms *= 1000;
            if (ms > 180000) {
                ms = 180000;
            }
        }
        func_02072610(G.http);
        G.ctx->result = -5;
        G.cfg.url = url;
        G.cfg.f4 = 0;
        G.cfg.bufSize = 0x1000;
        G.cfg.alloc = alloc;
        G.cfg.free = free;
        G.cfg.timeout = 120000;
        if (func_02072094(G.http, &G.cfg)) FAIL(1);
        if (func_02072858(G.http, data)) FAIL(8);
        if (func_0207215c(G.http)) FAIL(1);
        Run();
        switch (G.http->res) {
        case 2:
            G.ctx->result = -1;
        default:
            FAIL(3);
        case 8:
            break;
        }
        if (func_02072b2c(G.http, 1) != 1) FAIL(2);
        loc = G.http->body;
        if (loc == NULL) FAIL(2);
        G.ctx->data = alloc(0, func_020e378c(loc) + 1);
        p = G.ctx->data;
        if (p == NULL) FAIL(4);
        func_020e3818(p, loc, func_020e378c(loc) + 1);
        func_02072610(G.http);
        func_020d6ec8(ms);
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
