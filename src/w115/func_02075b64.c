// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    u16 len;        /* 0x004 */
    u8 buf[0x100];  /* 0x006 */
    s16 f106;       /* 0x106 */
    s16 f108;       /* 0x108 */
    s16 f10a;       /* 0x10a */
    s16 f10c;       /* 0x10c */
    s16 f10e;       /* 0x10e */
    u8 pad110[6];
    u8 err;         /* 0x116 */
} W60Req_02075b64;

typedef struct {
    u8 pad0[0x14];
    void *buf;      /* 0x14 */
} W60Ctx_02075b64;

extern u32 data_0211eb40;
extern u32 data_0211eb4c;
extern W60Ctx_02075b64 data_0211dd74;
extern s32 data_0210d470;
void func_02076684(void);
void *func_02075b44(u32 size);
void func_02076a2c(s32 v);
s32 func_02075c54(W60Req_02075b64 *o);
void func_02075b54(void *p);
void func_02077c70(s32 s);

s32 func_02075b64(W60Req_02075b64 *o) {
    s32 err;
    s32 r;

    if (o->f106 == 0 || o->f106 < -1 || o->f108 < -1 || o->f10a == 0 || o->f10a < -1 || o->f10c < -1 ||
        o->f10e < -1 || o->len == 0 || o->len > 0x100 || o->buf[o->len - 1] != 0) {
        err = -1;
    } else {
        err = 0;
    }
    if (data_0211eb40 == 0 || data_0211eb4c == 0) {
        err = -1;
    }
    if (err == -1) {
        o->err = 15;
        func_02076684();
        return -1;
    }
    data_0211dd74.buf = func_02075b44(0x5f8);
    if (data_0211dd74.buf == NULL) {
        o->err = 15;
        func_02076684();
        return -1;
    }
    func_02076a2c(-1);
    r = func_02075c54(o);
    func_02075b54(data_0211dd74.buf);
    func_02076684();
    if (data_0210d470 != -1) {
        func_02077c70(data_0210d470);
    }
    return r;
}

#pragma thumb reset
