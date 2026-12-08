#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

W33Conn *func_0209a7f8(u8 aid);
BOOL func_0209a0cc(u8 aid, s32 type);
void func_0209a408(W33Hdr *hdr, s32 type, s32 size);
void func_0209a830(u8 aid, const void *buf, s32 size, s32 flag);
s32 func_0209ad6c(u8 aid);

BOOL func_0209a144(s32 type, u8 aid, void *buf, s32 size) {
    W33Conn *c;
    s32 n;
    u32 total;
    W33Hdr hdr;

    c = func_0209a7f8(aid);
    if (!func_0209a0cc(aid, type)) {
        return FALSE;
    }
    c->busy = 1;
    c->buf = buf;
    c->done = 0;
    c->total = size;
    func_0209a408(&hdr, type, size);
    func_0209a830(aid, &hdr, 8, 1);
    n = data_02120d5c->maxSize;
    if (size <= n) {
        n = size;
    }
    if (n > func_0209ad6c(aid)) {
        return TRUE;
    }
    func_0209a830(aid, buf, n, 1);
    c->done += n;
    total = c->total;
    if (c->done == total) {
        c->busy = 0;
        c->buf = NULL;
        c->done = 0;
        c->total = 0;
        if (data_02120d5c->sendCb && type == 1) {
            data_02120d5c->sendCb(total, aid, data_02120d5c->sendArg);
        }
    }
    return TRUE;
}

#pragma thumb reset
