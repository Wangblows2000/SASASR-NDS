#include <nitro/types.h>
#include "libs/GameSpy/ghttp/ghttpCallbacks.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/nonport.h"

#pragma thumb on

void ghiCallCompletedCallback(W34GConn *c) {
    W34GConnCb cb;
    char *buf;
    s32 r;
    if (c->err != 0) {
        gsDebugFormat(8, 0, 2, data_0210f6b8, c->sockErr);
    }
    cb = c->cb;
    if (cb != 0) {
        if (c->unkC == 0) {
            buf = c->recvData;
        } else {
            buf = 0;
        }
        r = cb(c->req, c->err, buf, c->recvLen, c->param);
        if (buf != 0 && r == 0) {
            c->unk100 = 1;
        }
    }
}

void ghiCallProgressCallback(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        ((s32 (*)())t0)(*(u32 *)((u8 *)p0 + 0x4), *(u32 *)((u8 *)p0 + 0x10), p1, p2, *(u32 *)((u8 *)p0 + 0x124), *(u32 *)((u8 *)p0 + 0x128), *(u32 *)((u8 *)p0 + 0x48));
    }
}

void ghiCallPostCallback(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x174) != 0) {
        s32 t0 = ArrayLength((u8 *)*(u32 *)((u8 *)p0 + 0x164));
        ((s32 (*)())*(u32 *)((u8 *)p0 + 0x174))(*(u32 *)((u8 *)p0 + 0x4), *(u32 *)((u8 *)p0 + 0x16c), *(u32 *)((u8 *)p0 + 0x170), *(u32 *)((u8 *)p0 + 0x168), t0, *(u32 *)((u8 *)p0 + 0x48));
    }
}

#pragma thumb reset

