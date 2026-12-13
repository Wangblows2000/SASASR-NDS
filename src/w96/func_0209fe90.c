#include <nitro/types.h>
#include "w96/ssl.h"

#pragma thumb on

typedef struct UnkStruct_0209fe90 {
    W96Ssl *ssl;        /* 0x00 */
    u8 pad4[8];
    s32 active;         /* 0x0c */
} UnkStruct_0209fe90;

extern const u8 data_0210f854[];
extern const u8 data_0210f888[];
extern const u8 data_0210f88c[];

s32 func_0209fe90(void *unused, UnkStruct_0209fe90 *conn, const u8 *data, s32 len, u8 *out, s32 *outLen) {
    W96Md5Ctx md5;
    u8 tmp[20];
    u16 hl;
    s32 i;
    W96Ssl *s;
    s32 pos;
    s32 mlen = 16;

    if (conn == NULL) {
        goto done;
    }
    s = conn->ssl;
    if (s == NULL || conn->active == 0) {
        if (len > *outLen) {
            return 2;
        }
        func_020e1294(out, data, len);
        *outLen = *outLen + len;
        goto done;
    }
    hl = (u16)len;
    pos = 0;
    *(u16 *)tmp = ((hl >> 8) & 0xff) | ((hl << 8) & 0xff00);
    if (*outLen < len + 5) {
        return 2;
    }
    out[0] = 0x17;
    out[1] = 3;
    pos += 5;
    out[2] = 0;
    func_0209b2d0(&md5);
    func_0209b2f8(&md5, s->macA, s->macLenA);
    func_0209b2f8(&md5, data_0210f854, 0x30);
    func_0209b2f8(&md5, s->seqA, 8);
    func_0209b2f8(&md5, data_0210f888, 1);
    func_0209b2f8(&md5, tmp, 2);
    func_0209b2f8(&md5, data, len);
    func_0209b370(tmp + 2, &md5);
    func_0209b2d0(&md5);
    func_0209b2f8(&md5, s->macA, s->macLenA);
    func_0209b2f8(&md5, data_0210f88c, 0x30);
    func_0209b2f8(&md5, tmp + 2, 16);
    func_0209b370(tmp + 2, &md5);
    func_0209d950(s->rc4A, data, out + pos, len);
    pos += len;
    func_0209d950(s->rc4A, tmp + 2, out + pos, mlen);
    func_0209f840(out + 3, (u32)(pos + 16) - 5, 2);
    pos += mlen;
    *outLen = *outLen - pos;
    i = 7;
    while (i >= 0) {
        if (s->seqA[i] == 0xff) {
            s->seqA[i] = 0;
            i--;
        } else {
            s->seqA[i]++;
            i = 0;
        }
    }
done:
    return 1;
}

#pragma thumb reset
