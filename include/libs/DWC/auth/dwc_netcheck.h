#ifndef LIBS_DWC_AUTH_DWC_NETCHECK_H
#define LIBS_DWC_AUTH_DWC_NETCHECK_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct AuthCfg_02072fc0 AuthCfg_02072fc0;
typedef struct Ctx_02072fc0 Ctx_02072fc0;
typedef struct HttpCfg_02072fc0 HttpCfg_02072fc0;
typedef struct Http_02072fc0 Http_02072fc0;
typedef struct OSThread OSThread;
typedef struct TestUrl_02072fc0 TestUrl_02072fc0;
typedef struct W24Cfg W24Cfg;
typedef struct Work_02072fc0 Work_02072fc0;

typedef void *(*W24AllocFn)(u32 a, u32 size);

typedef void (*W24FreeFn)(u32 a, void *p, u32 c);

struct W24Cfg {
    W24AllocFn alloc;
    W24FreeFn free;
    u32 f8;
};

typedef void *(*AllocFn_02072fc0)(u32 heap, u32 size);

typedef void (*FreeFn_02072fc0)(u32 heap, void *p, u32 size);

struct Ctx_02072fc0 {
    u8 pad0[0x1000];
    s32 state;              /* 0x1000 */
    s32 result;             /* 0x1004 */
    u8 pad1008[0x100];
    AllocFn_02072fc0 alloc; /* 0x1108 */
    FreeFn_02072fc0 free;   /* 0x110c */
    s32 f1110;
    char *url;              /* 0x1114 */
    char *data;             /* 0x1118 */
};

struct Http_02072fc0 {
    u8 pad0[0x1020];
    s32 res;                /* 0x1020 */
    u8 pad1024[0x108];
    s32 f112c;              /* 0x112c */
    u8 pad1130[0x1a44 - 0x1130];
    char *body;             /* 0x1a44 */
    u8 pad1a48[0x1b74 - 0x1a48];
    OSThread thread; /* 0x1b74 */
};

struct HttpCfg_02072fc0 {
    char *url;
    s32 f4;
    s32 bufSize;
    AllocFn_02072fc0 alloc;
    FreeFn_02072fc0 free;
    s32 f14;
    s32 timeout;
};

struct AuthCfg_02072fc0 {
    u16 name[0x1a];
    char pass[0xc];
    AllocFn_02072fc0 alloc;
    FreeFn_02072fc0 free;
};

struct Work_02072fc0 {
    Http_02072fc0 *http;    /* 0x00 */
    Ctx_02072fc0 *ctx;      /* 0x04 */
    s32 f8;
    s32 fc;                 /* 0x0c */
    s32 mode;               /* 0x10 */
    s32 f14;                /* 0x14 */
    u8 pad18[0x18];
    HttpCfg_02072fc0 cfg;   /* 0x30 */
};

struct TestUrl_02072fc0 {
    s32 f0;
    char *url;
};

#ifdef __cplusplus
extern "C" {
#endif

extern TestUrl_02072fc0 kConntestServer_dwc_netcheck;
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
extern Work_02072fc0 sNetcheck_dwc_netcheck;
extern AuthCfg_02072fc0 sAuthParam_dwc_netcheck;

s32 DWC_Netcheck_Create(W24Cfg *cfg);
void DWC_Netcheck_Destroy(void);
void DWC_Netcheck_Abort(void);
s32 DWC_Netcheck_GetError(void);
s32 DWC_Netcheck_GetReturnCode(void);
void DWCi_Netcheck_StartThread(void);
void DWCi_Netcheck_Thread(void *arg);
void DWCi_Netcheck_SetError(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AUTH_DWC_NETCHECK_H */
