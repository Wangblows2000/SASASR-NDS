#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

extern char data_0210f6d4[];

struct UnkStruct_0209efec;
typedef s32 (*UnkCb_0209efec)(struct UnkStruct_0209efec *c, void *sub, char *in, s32 *inLen, char *out, s32 *outLen);

typedef struct UnkStruct_0209efec {
    u8 pad0[0x9c];
    W34GBuf out;            /* 0x9c */
    W34GBuf in;             /* 0xc0 */
    u8 padE4[0x190 - 0xe4];
    u8 sub[0x1c];           /* 0x190 */
    UnkCb_0209efec cb1AC;   /* 0x1ac */
} UnkStruct_0209efec;

BOOL ghiResizeBuffer(W34GBuf *b, s32 grow);
void ghiResetBuffer(W34GBuf *b);
void memmove(void *dst, const void *src, u32 n);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);

BOOL ghiDecryptReceivedData(UnkStruct_0209efec *c) {
    s32 inLen = 0;
    s32 outLen = 0;
    s32 r;
    s32 n;
    s32 pos;
    s32 olen;
    char *src;
    char *dst;
    do {
        do {
            pos = c->in.pos;
            src = c->in.data + pos;
            inLen = c->in.len - pos;
            olen = c->out.len;
            dst = c->out.data + olen;
            outLen = c->out.cap - olen;
            r = c->cb1AC(c, c->sub, src, &inLen, dst, &outLen);
            if (r == 2) {
                if (!ghiResizeBuffer(&c->out, c->out.growBy)) {
                    return FALSE;
                }
            } else if (r == 3) {
                return FALSE;
            }
        } while (r == 2 && outLen == 0);
        if (inLen > c->in.len) {
            gsDebugFormat(8, 4, 1, data_0210f6d4, inLen, c->in.len);
            return FALSE;
        }
        c->in.pos += inLen;
        c->out.len += outLen;
    } while (outLen > 0);
    if (c->in.pos > 0xff) {
        n = c->in.len - c->in.pos;
        if (n == 0) {
            ghiResetBuffer(&c->in);
        } else {
            memmove(c->in.data, c->in.data + c->in.pos, n);
            c->in.pos = 0;
            c->in.len = n;
        }
    }
    return TRUE;
}

#pragma thumb reset
