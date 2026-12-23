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

extern u32 sAossDriver;
extern u32 data_0211eb4c;
extern W60Ctx_02075b64 sAossState;
extern s32 sAossConnectionState;
void AOSS_FreeWlanInfo(void);
void *AOSS_Alloc(u32 size);
void AOSS_SetProgress(s32 v);
s32 AOSS_RunProtocol(W60Req_02075b64 *o);
void AOSS_Free(void *p);
void AOSS_CloseSocket(s32 s);

s32 AOSS_Run(W60Req_02075b64 *o) {
    s32 err;
    s32 r;

    if (o->f106 == 0 || o->f106 < -1 || o->f108 < -1 || o->f10a == 0 || o->f10a < -1 || o->f10c < -1 ||
        o->f10e < -1 || o->len == 0 || o->len > 0x100 || o->buf[o->len - 1] != 0) {
        err = -1;
    } else {
        err = 0;
    }
    if (sAossDriver == 0 || data_0211eb4c == 0) {
        err = -1;
    }
    if (err == -1) {
        o->err = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    sAossState.buf = AOSS_Alloc(0x5f8);
    if (sAossState.buf == NULL) {
        o->err = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    AOSS_SetProgress(-1);
    r = AOSS_RunProtocol(o);
    AOSS_Free(sAossState.buf);
    AOSS_FreeWlanInfo();
    if (sAossConnectionState != -1) {
        AOSS_CloseSocket(sAossConnectionState);
    }
    return r;
}

#pragma thumb reset
