#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

u8 func_0209a81c(u8 aid);
u16 func_0209a424(const void *buf);
void func_020d5208(const void *src, void *dst, u32 size);

void func_0209ac04(u8 aid, const void *buf, s32 size) {
    W33Conn *c = &data_02120d5c->conn[aid];
    u16 type;
    W33Hdr hdr;
    c->unk1E = func_0209a81c(aid);
    type = func_0209a424(buf);
    switch (type) {
    case 0:
        break;
    case 1:
        if (size != 8) {
            return;
        }
        func_020d5208(buf, &hdr, 8);
        *(volatile u32 *)&hdr.size = hdr.size;
        c->unk18 = hdr.size;
        c->unk10 = 0;
        if (c->recvBuf != NULL && c->recvBufSize >= c->unk18) {
            c->unk1D = 2;
        } else {
            c->unk1D = 4;
        }
        break;
    case 2:
    case 3:
    case 4:
        c->unk1D = 3;
        break;
    }
    c->type = type;
}

#pragma thumb reset
