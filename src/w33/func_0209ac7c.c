#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

u8 func_0209a81c(u8 aid);
void func_02075758(s32 kind, s32 code);
void func_020d5208(const void *src, void *dst, u32 size);
u64 func_020d7dd8(void);

void func_0209ac7c(u8 aid, const void *buf, s32 size) {
    W33Conn *c = &data_02120d5c->conn[aid];
    s32 total;
    if (func_0209a81c(aid) == 2) {
        if (c->unk10 + size > c->recvBufSize) {
            func_02075758(6, -0x17d54);
            return;
        }
        func_020d5208(buf, (u8 *)c->recvBuf + c->unk10, size);
    }
    c->unk10 += size;
    total = c->unk18;
    if (c->unk10 == total) {
        c->unk1D = 1;
        c->unk10 = 0;
        c->unk18 = 0;
        if (data_02120d5c->recvCb) {
            data_02120d5c->recvCb(aid, c->recvBuf, total, data_02120d5c->recvArg);
        }
    }
    if (data_02120d5c->unk708 && c->unk2C) {
        *(u64 *)c->time = func_020d7dd8();
    }
}

#pragma thumb reset
