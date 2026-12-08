#ifndef W39_DWCCTX_H
#define W39_DWCCTX_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* data_02121b7c: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */
typedef struct {
    u8 pad0[0x1294];
    u8 alarm[0x12c0 - 0x1294];
    u32 f12c0;
    u32 f12c4;
    u32 f12c8;
    u32 f12cc;
    void (*cb)(void *arg);
    u32 f12d4;
    u16 f12d8;
    u16 f12da;
    u8 f12dc;
    u8 f12dd;
    u8 state;
    u8 f12df;
    u8 f12e0[4];
    u8 f12e4[6];
    u16 f12ea;
    u8 f12ec[4];
} W39Ctx;

/* pool at ctx->f12c4 (size ctx->f12c8): header + 0xd0-byte entries, doubly linked */
typedef struct W39PoolEnt W39PoolEnt;
struct W39PoolEnt {
    u8 used;
    u8 pad1;
    u16 id;
    u32 key;
    W39PoolEnt *f8;
    W39PoolEnt *fc;
    u8 data[0xd0 - 0x10];
};

typedef struct {
    u32 count;
    W39PoolEnt *f4;
    W39PoolEnt *f8;
    W39PoolEnt ents[1];
} W39Pool;

typedef struct {
    u32 f0;
    W39Ctx *ctx;
} W39CtxHolder;

extern W39CtxHolder data_02121b7c;

int func_020d83fc(void);
void func_020d8410(int en);

#ifdef __cplusplus
}
#endif

#endif
