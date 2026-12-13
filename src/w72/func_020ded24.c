#include <nitro/types.h>

typedef struct {
    u32 buf;         /* 0x00 */
    u16 bufSize;     /* 0x04 */
    u16 _6;          /* 0x06 */
    u16 _8;          /* 0x08 */
    u8 mac[6];       /* 0x0a */
    u16 mode;        /* 0x10 */
    u16 ssidLen;     /* 0x12 */
    u8 ssid[0x20];   /* 0x14 */
    u16 _34;         /* 0x34 */
} UnkParam_020ded24;

typedef struct {
    u16 cmd;         /* 0x00 */
    u16 _2;          /* 0x02 */
    u32 buf;         /* 0x04 */
    u16 bufSize;     /* 0x08 */
    u16 _a;          /* 0x0a */
    u8 mac[6];       /* 0x0c */
    u16 mode;        /* 0x12 */
    u16 ssidLen;     /* 0x14 */
    u8 ssid[0x20];   /* 0x16 */
    u16 _36;         /* 0x36 */
    u8 _38[4];
} UnkReq_020ded24;

s32 func_020de274(u32 a, u32 b, u32 c, u32 d);
void func_020de114(u32 cmd, void *cb);
void func_020d5208(const void *src, void *dst, u32 size);
s32 func_020de1e0(void *req, u32 size);

#pragma thumb on
s32 func_020ded24(void *cb, const UnkParam_020ded24 *p) {
    s32 r;
    UnkReq_020ded24 req;
    u16 mode;

    r = func_020de274(3, 2, 3, 5);
    if (r != 0) {
        return r;
    }
    if (p == NULL) {
        return 6;
    }
    if (p->buf == 0) {
        return 6;
    }
    if (p->bufSize > 0x400) {
        return 6;
    }
    if (p->ssidLen > 0x20) {
        return 6;
    }
    mode = p->mode;
    if (mode != 0 && mode != 1 && mode != 2 && mode != 3) {
        return 6;
    }
    if ((u16)(mode + 0xfffe) <= 1 && p->_34 > 0x20) {
        return 6;
    }
    func_020de114(0x26, cb);
    req.cmd = 0x26;
    req._2 = p->_6;
    req.buf = p->buf;
    req.bufSize = p->bufSize;
    req._a = p->_8;
    func_020d5208(p->mac, req.mac, 6);
    req.mode = p->mode;
    req._36 = p->_34;
    req.ssidLen = p->ssidLen;
    func_020d5208(p->ssid, req.ssid, 0x20);
    r = func_020de1e0(&req, sizeof(req));
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
