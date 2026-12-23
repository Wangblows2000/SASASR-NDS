#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_uncomp_stream.h"

#pragma thumb on

void MI_InitUncompContextLZ(u8 *p0, s32 p1, u8 *p2) {
    s32 t0 = *(u32 *)p2;
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0x4) = ((u32)t0 >> 8);
    *(u8 *)((u8 *)p0 + 0x11) = 3;
    *(u8 *)((u8 *)p0 + 0xf) = 0;
    *(u8 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u16 *)((u8 *)p0 + 0xc) = 0;
    *(u8 *)((u8 *)p0 + 0xe) = 0;
    s32 v1 = 0;
    if (((u32)(t0 << 0x1c) >> 0x1c) != 0) {
        v1 = 1;
    }
    *(u8 *)((u8 *)p0 + 0x12) = v1;
}

#pragma thumb reset

/* what MI_InitUncompContextLZ fills in */
typedef struct UncompContextLZ {
    /* 00 */ u8 *dst;
    /* 04 */ s32 remain;
    /* 08 */ u32 length;   /* bytes of the reference read so far */
    /* 0c */ u16 pending;  /* 16-bit version: halfword being put together */
    /* 0e */ u8 shift;
    /* 0f */ u8 flags;
    /* 10 */ u8 flagBits;
    /* 11 */ u8 lengthStep; /* 3: at the start of a reference, 0: length is complete */
    /* 12 */ u8 ext;
} UncompContextLZ;

/* Read the length part of a reference. FALSE: the source ended. */
static inline BOOL ReadLength(UncompContextLZ *c, const u8 **src, u32 *len)
{
    while (c->lengthStep != 0) {
        u32 b = *(*src)++;
        if (!c->ext) {
            c->length = b + 0x30;
            c->lengthStep = 0;
        } else if (c->lengthStep == 3) {
            if (b & 0xe0) {
                c->length = b + 0x10;
                c->lengthStep = 0;
            } else if (b & 0x10) {
                c->length = 0x1110 + ((b & 0xf) << 16);
                c->lengthStep = 2;
            } else {
                c->length = 0x110 + ((b & 0xf) << 8);
                c->lengthStep = 1;
            }
        } else if (c->lengthStep == 2) {
            c->length += b << 8;
            c->lengthStep = 1;
        } else {
            c->length += b;
            c->lengthStep = 0;
        }
        if (--*len == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

s32 MI_ReadUncompLZ8(void *ctx, const u8 *src, u32 len) {
    UncompContextLZ *c = ctx;
    if (c->remain <= 0) {
        return c->remain;
    }
    for (;;) {
        if (c->flagBits == 0) {
            if (c->remain <= 0 || len == 0) {
                break;
            }
            c->flags = *src++;
            c->flagBits = 8;
            len--;
            continue;
        }
        if (len == 0) {
            break;
        }
        if (!(c->flags & 0x80)) {
            *c->dst++ = *src++;
            c->remain--;
            len--;
        } else {
            u32 offset;
            if (!ReadLength(c, &src, &len)) {
                break;
            }
            offset = (((c->length & 0xf) << 8) | *src++) + 1;
            len--;
            c->lengthStep = 3;
            for (c->length >>= 4; c->length != 0; c->length--) {
                *c->dst = c->dst[-(s32)offset];
                c->dst++;
                c->remain--;
            }
        }
        if (c->remain == 0) {
            break;
        }
        c->flags <<= 1;
        c->flagBits--;
    }
    return c->remain;
}

static inline void PutByte16(UncompContextLZ *c, u32 b)
{
    c->pending |= b << c->shift;
    c->shift += 8;
    if (c->shift == 16) {
        *(u16 *)c->dst = c->pending;
        c->dst += 2;
        c->remain -= 2;
        c->pending = 0;
        c->shift = 0;
    }
}

s32 MI_ReadUncompLZ16(void *ctx, const u8 *src, u32 len) {
    UncompContextLZ *c = ctx;
    if (c->remain <= 0) {
        return c->remain;
    }
    for (;;) {
        if (c->flagBits == 0) {
            if (c->remain <= 0 || len == 0) {
                break;
            }
            c->flags = *src++;
            c->flagBits = 8;
            len--;
            continue;
        }
        if (len == 0) {
            break;
        }
        if (!(c->flags & 0x80)) {
            PutByte16(c, *src++);
            len--;
        } else {
            u32 offset;
            if (!ReadLength(c, &src, &len)) {
                break;
            }
            offset = (((c->length & 0xf) << 8) | *src++) + 1;
            len--;
            c->lengthStep = 3;
            for (c->length >>= 4; c->length != 0; c->length--) {
                u32 back = offset - (c->shift >> 3);
                if (back == 0) {
                    /* the original masks with 0xf, not 0xff */
                    PutByte16(c, c->pending & 0xf);
                } else {
                    u32 h = *(u16 *)(c->dst - ((back + 1) >> 1) * 2);
                    PutByte16(c, (back & 1) ? h >> 8 : h & 0xff);
                }
            }
        }
        if (c->remain == 0) {
            break;
        }
        c->flags <<= 1;
        c->flagBits--;
    }
    return c->remain;
}

