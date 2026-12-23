#include <nitro/types.h>

#pragma thumb on

extern char data_0210f66c[];

struct UnkCtx_0209ec58;
typedef s32 (*UnkCb_0209ec58)(struct UnkCtx_0209ec58 *ctx, void *sub, const char *src, s32 len, u8 *dst, s32 *avail);

typedef struct UnkCtx_0209ec58 {
    u8 pad0[0x190];
    u8 sub[4];              /* 0x190 */
    void *unk194;           /* 0x194 */
    u8 pad198[4];
    void *unk19C;           /* 0x19c */
    u8 pad1A0[0x1a8 - 0x1a0];
    UnkCb_0209ec58 cb1A8;   /* 0x1a8 */
} UnkCtx_0209ec58;

typedef struct UnkObj_0209ec58 {
    UnkCtx_0209ec58 *ctx;   /* 0x00 */
    u8 *buf;                /* 0x04 */
    s32 size;               /* 0x08 */
    s32 used;               /* 0x0c */
    u8 pad10[4];
    s32 unk14;              /* 0x14 */
    u8 pad18[0x20 - 0x18];
    s32 unk20;              /* 0x20 */
} UnkObj_0209ec58;

BOOL ghiAppendDataToBuffer(UnkObj_0209ec58 *o, const char *s, s32 len);
BOOL ghiResizeBuffer(UnkObj_0209ec58 *o, s32 n);
s32 strlen(const char *s);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);

BOOL ghiEncryptDataToBuffer(UnkObj_0209ec58 *o, const char *s, s32 len) {
    s32 done = 0;
    s32 avail = 0;
    s32 chunk;
    s32 r;
    if (o == NULL) {
        return done;
    }
    if (s == NULL) {
        return done;
    }
    if (len < 0) {
        return done;
    }
    if (o->unk20 != 0) {
        return done;
    }
    if (o->ctx->unk194 == NULL || o->ctx->unk19C == NULL) {
        return ghiAppendDataToBuffer(o, s, len);
    }
    if (len == 0) {
        len = strlen(s);
    }
    if (len == 0) {
        return TRUE;
    }
    avail = o->size - o->used;
    do {
        chunk = len < 0x3f01 ? len : 0x3f01;
        r = o->ctx->cb1A8(o->ctx, o->ctx->sub, s + done, len, o->buf + o->used, &avail);
        if (r == 2) {
            if (!ghiResizeBuffer(o, o->unk14)) {
                return FALSE;
            }
            avail = o->size - o->used;
        } else if (r == 1) {
            done += chunk;
            o->used = o->size - avail;
        } else {
            gsDebugFormat(8, 4, 2, data_0210f66c, r);
            return FALSE;
        }
    } while (done < len);
    return TRUE;
}

#pragma thumb reset
