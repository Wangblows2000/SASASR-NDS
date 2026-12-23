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

u32 strlen(const char *s);
s32 ServerListConnect(UnkStruct_020b3cac *c);
void SetupListChallenge(UnkStruct_020b3cac *c);
void BufferAddByte(u8 **dst, s32 v, u32 *cnt);
void BufferAddIntLE(u8 **dst, u32 v, u32 *cnt);
void BufferAddNTS(u8 **dst, const char *s, u32 *cnt);
void BufferAddData(u8 **dst, const void *src, s32 n, u32 *cnt);
void BufferAddInt(u8 **dst, u32 v, u32 *cnt);
s32 send(s32 sock, const void *buf, s32 len, s32 flags);
void SBServerListDisconnect(UnkStruct_020b3cac *c);
void *gsimalloc(u32 size);

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

s32 SBServerListConnectAndQuery(UnkStruct_020b3cac *c, const char *a, const char *b, u32 flags, u32 extra) {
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
    if (strlen(a) > 0x100) {
        return 6;
    }
    if (strlen(b) > 0x100) {
        return 6;
    }
    ret = ServerListConnect(c);
    if (ret != 0) {
        return ret;
    }
    c->flags = flags;
    SetupListChallenge(c);
    cnt = 2;
    ptr = buf + 2;
    BufferAddByte(&ptr, 0, &cnt);
    BufferAddByte(&ptr, 1, &cnt);
    BufferAddByte(&ptr, 3, &cnt);
    BufferAddIntLE(&ptr, c->f6bc, &cnt);
    BufferAddNTS(&ptr, c->fc, &cnt);
    BufferAddNTS(&ptr, c->f30, &cnt);
    BufferAddData(&ptr, c->f74, 8, &cnt);
    BufferAddNTS(&ptr, b, &cnt);
    BufferAddNTS(&ptr, a, &cnt);
    BufferAddInt(&ptr, HTONL(flags), &cnt);
    if (c->flags & 8) {
        BufferAddInt(&ptr, c->f6a8, &cnt);
    }
    if (c->flags & 0x80) {
        BufferAddIntLE(&ptr, extra, &cnt);
    }
    len = (u8)((u16)cnt >> 8) | (((u16)cnt << 8) & 0xff00);
    __memcpy(buf, &len, 2);
    if (send(c->sock, buf, cnt, 0) <= 0) {
        SBServerListDisconnect(c);
        return 3;
    }
    c->state = 3;
    c->f7cc = 0;
    if (c->buf == NULL) {
        c->buf = gsimalloc(0x1000);
        if (c->buf == NULL) {
            return 5;
        }
        c->buflen = 0;
    }
    return 0;
}

#pragma thumb reset
