#include <nitro/types.h>

#pragma thumb on

typedef void *(*W60Alloc_02072094)(s32 heap, u32 size);

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    W60Alloc_02072094 alloc;  /* 0x0c */
    u32 f10;
    u32 f14;
    u32 f18;
} W60Cfg_02072094;

typedef struct {
    u8 pad0[0x1000];
    u8 f1000;                 /* 0x1000 */
    u8 pad1001[3];
    W60Cfg_02072094 cfg;      /* 0x1004 */
    s32 res;                  /* 0x1020 */
    u8 pad1024[0x1a08 - 0x1024];
    void *buf1;               /* 0x1a08 */
    void *buf2;               /* 0x1a0c */
    u8 pad1a10[0x1a44 - 0x1a10];
    u8 f1a44[0x28];           /* 0x1a44 */
    s32 f1a6c;                /* 0x1a6c */
    s32 f1a70;                /* 0x1a70 */
    u8 pad1a74[0x1c50 - 0x1a74];
} W60Obj_02072094;

void MI_CpuFill8(void *p, s32 v, u32 n);
BOOL DWCi_Http_AllocBuffer(W60Obj_02072094 *o, u8 *p, u32 v);
BOOL DWCi_Http_ParseUrl(W60Obj_02072094 *o, u32 v);
s32 DWCi_Http_WriteRequestLine(W60Obj_02072094 *o);

s32 DWC_Http_Create(W60Obj_02072094 *o, W60Cfg_02072094 *cfg) {
    W60Alloc_02072094 alloc = cfg->alloc;

    MI_CpuFill8(o, 0, sizeof(W60Obj_02072094));
    o->f1a6c = -1;
    o->f1a70 = -1;
    o->cfg = *cfg;
    o->buf1 = alloc(0, 0xb68);
    if (o->buf1 == NULL) {
        o->res = 1;
        return 1;
    }
    o->buf2 = alloc(0, 0x5ea);
    if (o->buf2 == NULL) {
        o->res = 1;
        return 1;
    }
    if (!DWCi_Http_AllocBuffer(o, o->f1a44, o->cfg.f8)) {
        o->res = 1;
        return 1;
    }
    if (!DWCi_Http_ParseUrl(o, cfg->f0)) {
        o->res = 1;
        return 1;
    }
    o->res = DWCi_Http_WriteRequestLine(o);
    if (o->res == 0) {
        o->f1000 = 0xff;
    }
    return o->res;
}

#pragma thumb reset
