#include <nitro/types.h>
#include <w34/gbuf.h>

#pragma thumb on

typedef struct UnkConn_020a2890 {
    u8 pad0[0xc];
    s32 mode;               /* 0x0c */
    u8 pad10[0x3c - 0x10];
    s32 err;                /* 0x3c */
    u8 pad40[0xe4 - 0x40];
    W34GBuf body;           /* 0xe4 */
    u8 pad108[0x120 - 0x108];
    s32 done;               /* 0x120 */
    s32 recvLen;            /* 0x124 */
    s32 contentLen;         /* 0x128 */
    u8 pad12c[0x154 - 0x12c];
    s32 unk154;            /* 0x154 */
} UnkConn_020a2890;

BOOL ghiAppendDataToBuffer(W34GBuf *b, const char *s, s32 n);
void ghiCallProgressCallback(UnkConn_020a2890 *c, char *buf, s32 len);

BOOL ghiDeliverIncomingFileData(UnkConn_020a2890 *c, char *data, s32 len) {
    char *buf;
    s32 n;
    c->recvLen += len;
    buf = NULL;
    n = 0;
    if (c->recvLen == c->contentLen || c->unk154 != 0) {
        c->done = 1;
    }
    if (c->mode == 0) {
        if (!ghiAppendDataToBuffer(&c->body, data, len)) {
            return FALSE;
        }
        buf = c->body.data;
        n = c->body.len;
    } else if (c->mode == 1) {
        if (len != 0) {
            c->done = 1;
            c->err = 0xd;
            return FALSE;
        }
        buf = data;
        n = len;
    } else if (c->mode == 2) {
        buf = data;
        n = len;
    }
    ghiCallProgressCallback(c, buf, n);
    return TRUE;
}

#pragma thumb reset
