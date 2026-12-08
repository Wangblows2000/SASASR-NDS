#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u8 pad0[2];
    u16 id;
} UnkEnt_020b57f4;

typedef struct {
    u8 pad0[4];
    u8 f4[0x3c - 4];
    u16 f3c;
} UnkObj_020b57f4;

W39Ctx *func_020b5490(void);
UnkEnt_020b57f4 *func_020b58f8(void *k);
UnkEnt_020b57f4 *func_020b585c(void);
UnkEnt_020b57f4 *func_020b58d4(void);
void func_020b59e8(UnkObj_020b57f4 *o, void *dst);
void func_020b5974(UnkEnt_020b57f4 *e);

void func_020b57f4(UnkObj_020b57f4 *o, u16 id) {
    W39Ctx *ctx = func_020b5490();
    UnkEnt_020b57f4 *e;
    if (ctx == 0) {
        return;
    }
    if (ctx->f12dc != 0) {
        return;
    }
    if (ctx->f12df == 1 && o->f3c != 0) {
        return;
    }
    e = func_020b58f8(o->f4);
    if (e == 0) {
        e = func_020b585c();
    }
    if (e == 0 && ctx->f12cc == 1) {
        e = func_020b58d4();
    }
    if (e != 0) {
        func_020b59e8(o, (u8 *)e + 0x10);
        e->id = id;
        func_020b5974(e);
    }
}

#pragma thumb reset
