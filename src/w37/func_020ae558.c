#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x40]; s32 mode; s32 hdrLen; } UnkStruct_020ae558_ctx;
typedef struct {
    u8 pad0[8];
    UnkStruct_020ae558_ctx *ctx;
    u8 padc[0x50 - 0xc];
    u8 buf[0x14];   /* 0x50 */
    u16 seq64;      /* 0x64 */
    u16 seq66;      /* 0x66 */
} UnkStruct_020ae558;

extern u8 data_02111720[];
s32 func_020acd14(void *);
BOOL func_020ad810(UnkStruct_020ae558 *);
BOOL func_020ae510(UnkStruct_020ae558 *, u16, s32);
void func_020acd44(void *, const void *, s32);
void func_020acd1c(void *, u8);
void func_020acd28(void *, u16);

BOOL func_020ae558(UnkStruct_020ae558 *o, s32 type, s32 total, BOOL *dropped) {
    u16 plen = total - o->ctx->hdrLen;
    if (func_020acd14(o->buf) < total) {
        if (!func_020ad810(o)) return FALSE;
        *dropped = TRUE;
        return TRUE;
    }
    if (!func_020ae510(o, o->seq64, total)) {
        if (!func_020ad810(o)) return FALSE;
        *dropped = TRUE;
        return TRUE;
    }
    if (o->ctx->mode == 2) {
        func_020acd44(o->buf, &plen, o->ctx->hdrLen);
    }
    func_020acd44(o->buf, data_02111720, 2);
    func_020acd1c(o->buf, type);
    func_020acd28(o->buf, o->seq64++);
    func_020acd28(o->buf, o->seq66);
    *dropped = FALSE;
    return TRUE;
}

#pragma thumb reset
