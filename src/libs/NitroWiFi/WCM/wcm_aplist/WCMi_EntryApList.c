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

W39Ctx *WCMi_GetSystemWork(void);
UnkEnt_020b57f4 *WcmSearchApList(void *k);
UnkEnt_020b57f4 *WcmAllocApList(void);
UnkEnt_020b57f4 *WcmGetLastApList(void);
void WCMi_CopyBssDesc(UnkObj_020b57f4 *o, void *dst);
void WcmAppendApList(UnkEnt_020b57f4 *e);

void WCMi_EntryApList(UnkObj_020b57f4 *o, u16 id) {
    W39Ctx *ctx = WCMi_GetSystemWork();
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
    e = WcmSearchApList(o->f4);
    if (e == 0) {
        e = WcmAllocApList();
    }
    if (e == 0 && ctx->f12cc == 1) {
        e = WcmGetLastApList();
    }
    if (e != 0) {
        WCMi_CopyBssDesc(o, (u8 *)e + 0x10);
        e->id = id;
        WcmAppendApList(e);
    }
}

#pragma thumb reset
