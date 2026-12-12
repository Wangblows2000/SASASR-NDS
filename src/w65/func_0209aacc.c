#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

extern u8 data_0210eee8[];
extern u8 data_0210eeec[];
u8 func_02091a40(void *p);
void func_02075758(s32 kind, s32 code);
s32 func_020e392c(const void *a, const void *b, u32 n);
s32 func_020e1324(const void *a, const void *b, u32 n);
void func_02098a00(const void *buf, s32 size);
void func_020d5208(const void *src, void *dst, u32 size);
BOOL func_0209195c(void);
u8 func_02091814(void);
void func_0209a884(u8 type, u8 aid, const void *buf, s32 size, s32 mode);
u64 func_020d7dd8(void);

void func_0209aacc(void *p, u8 *buf, s32 size) {
    u32 mask;
    W33RecvCb cb;
    s32 relay;
    s32 mine;
    u8 aid;
    u8 i;
    W33Conn *conn;
    aid = func_02091a40(p);
    relay = 0;
    mine = 0;
    if (aid == 0xff) {
        func_02075758(6, -0x17d68);
        return;
    }
    if ((u32)size >= 0x14 && func_020e392c(buf, data_0210eeec, 4) == 0) {
        func_02098a00(buf, size);
        return;
    }
    if (size >= 8 && func_020e1324(buf, data_0210eee8, 3) == 0) {
        relay = 1;
    }
    if (relay == 1) {
        aid = buf[3];
        func_020d5208(buf + 4, &mask, 4);
        if (func_0209195c() == 0) {
            u8 me = func_02091814();
            mine = 1;
            if (!(mask & (1 << me))) {
                return;
            }
        } else {
            for (i = 0; i < 32; i++) {
                if (mask & (1 << i)) {
                    if (i == func_02091814()) {
                        mine = 1;
                    } else {
                        func_0209a884(aid, i, buf, size, 0);
                    }
                }
            }
        }
        if (!mine) {
            return;
        }
    }
    conn = &data_02120d5c->conn[aid];
    if (relay == 1) {
        buf += 8;
        size -= 8;
    }
    if (conn->recvBuf != NULL && conn->recvBufSize >= size) {
        cb = data_02120d5c->recvCb;
        if (cb != NULL) {
            cb(aid, buf, size, data_02120d5c->recvArg);
        }
        if (data_02120d5c->unk708 != 0 && conn->unk2C != 0) {
            *(u64 *)conn->time = func_020d7dd8();
        }
    }
}

#pragma thumb reset
