#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[2];
} UnkB2_020b4a84;

typedef struct {
    u8 pad0[0x7c];
    u8 *buf;
    s32 len;
    u8 pad84[0x630];
    s32 sock;
} UnkStruct_020b4a84;

s32 ProcessPushKeyList(UnkStruct_020b4a84 *c, u8 *buf, s32 len);
s32 ProcessPushServer(UnkStruct_020b4a84 *c, u8 *buf, s32 len);
s32 send(s32 sock, u8 *buf, s32 len, s32 flags);
s32 ProcessDeleteServer(UnkStruct_020b4a84 *c, u8 *buf, s32 len);
s32 ProcessMaploop(UnkStruct_020b4a84 *c, u8 *buf, s32 len);
s32 ProcessPlayerSearch(UnkStruct_020b4a84 *c, u8 *buf, s32 len);
void memmove(void *dst, const void *src, u32 n);
void ErrorDisconnect(UnkStruct_020b4a84 *c);

s32 ProcessAdHocData(UnkStruct_020b4a84 *c) {
    u16 len;
    s32 ret = 0;
    u8 *p;

    if (c->len < 3) {
        goto done;
    }
    do {
        p = c->buf;
        {
            u8 *d = (u8 *)&len;
            d[0] = p[0];
            d[1] = p[1];
        }
        len = (u16)(((len >> 8) & 0xff) | ((len << 8) & 0xff00));
        if (len > 0x1000) {
            ret = 4;
            goto done;
        }
        if (c->len < len) {
            return 0;
        }
        switch ((s8)p[2]) {
        case 0:
            break;
        case 1:
            ret = ProcessPushKeyList(c, p + 3, len - 3);
            break;
        case 2:
            ret = ProcessPushServer(c, p + 3, len - 3);
            break;
        case 3:
            if (send(c->sock, p, len, 0) <= 0) {
                return 3;
            }
            break;
        case 4:
            ret = ProcessDeleteServer(c, p + 3, len - 3);
            break;
        case 5:
            ret = ProcessMaploop(c, p + 3, len - 3);
            break;
        case 6:
            ret = ProcessPlayerSearch(c, p + 3, len - 3);
            break;
        }
        if ((c->len -= len) != 0 && c->buf != NULL) {
            memmove(c->buf, c->buf + len, c->len);
        }
    } while (ret == 0 && c->len >= 3);
done:
    if (ret != 0) {
        ErrorDisconnect(c);
    }
    return ret;
}

#pragma thumb reset
