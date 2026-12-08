#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x44]; s32 hdrLen; } UnkStruct_020ae0c8_ctx;
typedef struct { u8 pad0[8]; UnkStruct_020ae0c8_ctx *ctx; } UnkStruct_020ae0c8;

BOOL func_020adf78(UnkStruct_020ae0c8 *, const u8 *, s32);
BOOL func_020adfac(UnkStruct_020ae0c8 *, const u8 *, s32);
BOOL func_020ae03c(UnkStruct_020ae0c8 *, const u8 *, s32);
BOOL func_020ae044(UnkStruct_020ae0c8 *, const u8 *, s32);
BOOL func_020ae0a0(UnkStruct_020ae0c8 *);

BOOL func_020ae0c8(UnkStruct_020ae0c8 *o, s32 type, const u8 *data, s32 len) {
    s32 hdr = o->ctx->hdrLen + 3;
    s32 rem = len - hdr;
    if (type == 0x64) {
        if (!func_020adf78(o, data + hdr, rem)) return FALSE;
    } else if (type == 0x65) {
        if (!func_020adfac(o, data + hdr, rem)) return FALSE;
    } else if (type == 0x66) {
        if (!func_020ae03c(o, data, len)) return FALSE;
    } else if (type == 0x67) {
        if (!func_020ae044(o, data + hdr, rem)) return FALSE;
    } else if (type == 0x68) {
        if (!func_020ae0a0(o)) return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
