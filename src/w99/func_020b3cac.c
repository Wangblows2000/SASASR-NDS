#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u8 pad4[8];
    char fc[0x24];
    char f30[0x44];
    u8 f74[8];
    void *buf;
    s32 buflen;
    u8 pad84[0x6a8 - 0x84];
    u32 f6a8;
    u8 pad6ac[8];
    s32 sock;
    u8 pad6b8[4];
    u32 f6bc;
    u8 pad6c0[0x7c8 - 0x6c0];
    u32 flags;
    u32 f7cc;
} UnkStruct_020b3cac;

extern char data_021136a4[];

u32 func_020e378c(const char *s);
s32 func_020b3a00(UnkStruct_020b3cac *c);
void func_020b3ba0(UnkStruct_020b3cac *c);
void func_020b3af8(u8 **dst, s32 v, u32 *cnt);
void func_020b3b38(u8 **dst, u32 v, u32 *cnt);
void func_020b3ac4(u8 **dst, const char *s, u32 *cnt);
void func_020b3b84(u8 **dst, const void *src, s32 n, u32 *cnt);
void func_020b3b0c(u8 **dst, u32 v, u32 *cnt);
s32 func_0209bdc8(s32 sock, const void *buf, s32 len, s32 flags);
void func_020b3ed0(UnkStruct_020b3cac *c);
void *func_0209c67c(u32 size);

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

s32 func_020b3cac(UnkStruct_020b3cac *c, const char *a, const char *b, u32 flags, u32 extra) {
    u8 buf[0x300];
    u32 cnt;
    u8 *ptr;
    u16 len;
    s32 ret;

    if (a == NULL) {
        a = data_021136a4;
    }
    if (b == NULL) {
        b = data_021136a4;
    }
    if (func_020e378c(a) > 0x100) {
        return 6;
    }
    if (func_020e378c(b) > 0x100) {
        return 6;
    }
    ret = func_020b3a00(c);
    if (ret != 0) {
        return ret;
    }
    c->flags = flags;
    func_020b3ba0(c);
    cnt = 2;
    ptr = buf + 2;
    func_020b3af8(&ptr, 0, &cnt);
    func_020b3af8(&ptr, 1, &cnt);
    func_020b3af8(&ptr, 3, &cnt);
    func_020b3b38(&ptr, c->f6bc, &cnt);
    func_020b3ac4(&ptr, c->fc, &cnt);
    func_020b3ac4(&ptr, c->f30, &cnt);
    func_020b3b84(&ptr, c->f74, 8, &cnt);
    func_020b3ac4(&ptr, b, &cnt);
    func_020b3ac4(&ptr, a, &cnt);
    func_020b3b0c(&ptr, HTONL(flags), &cnt);
    if (c->flags & 8) {
        func_020b3b0c(&ptr, c->f6a8, &cnt);
    }
    if (c->flags & 0x80) {
        func_020b3b38(&ptr, extra, &cnt);
    }
    len = (u8)((u16)cnt >> 8) | (((u16)cnt << 8) & 0xff00);
    __memcpy(buf, &len, 2);
    if (func_0209bdc8(c->sock, buf, cnt, 0) <= 0) {
        func_020b3ed0(c);
        return 3;
    }
    c->state = 3;
    c->f7cc = 0;
    if (c->buf == NULL) {
        c->buf = func_0209c67c(0x1000);
        if (c->buf == NULL) {
            return 5;
        }
        c->buflen = 0;
    }
    return 0;
}

#pragma thumb reset
