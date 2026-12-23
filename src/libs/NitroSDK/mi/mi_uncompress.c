#include <nitro/types.h>
#include "libs/NitroSDK/mi/mi_uncompress.h"

void MI_UncompressLZ8(const void *src, void *dest) {
    const u8 *s = (const u8 *)src + 4;
    u8 *d = dest;
    u32 header = *(const u32 *)src;
    s32 remain = header >> 8;
    BOOL ext = (header & 0xf) != 0;

    while (remain > 0) {
        u32 flags = *s++;
        s32 i;
        for (i = 0; i < 8 && remain > 0; i++, flags <<= 1) {
            if (!(flags & 0x80)) {
                *d++ = *s++;
                remain--;
                continue;
            }
            {
                s32 count = 3;
                u32 b = *s;
                u32 offset;
                if (ext) {
                    if (b & 0xe0) {
                        count = 1;
                    } else {
                        s++;
                        count = (b & 0xf) << 4;
                        if (b & 0x10) {
                            count = (count << 8) + (*s++ << 4) + 0x100;
                        }
                        count += 0x11;
                        b = *s;
                    }
                }
                count += b >> 4;
                offset = (((b & 0xf) << 8) | s[1]) + 1;
                s += 2;
                remain -= count;
                do {
                    *d = d[-(s32)offset];
                    d++;
                } while (--count > 0);
            }
        }
    }
}

/* The same data as MI_UncompressLZ8, written 16 bits at a time (an odd last byte is not written). */
void MI_UncompressLZ16(const void *src, void *dest) {
    const u8 *s = (const u8 *)src + 4;
    u16 *d = dest;
    u32 header = *(const u32 *)src;
    s32 remain = header >> 8;
    BOOL ext = (header & 0xf) != 0;
    u32 pending = 0;
    u32 shift = 0;

    while (remain > 0) {
        u32 flags = *s++;
        s32 i;
        for (i = 0; i < 8 && remain > 0; i++, flags <<= 1) {
            if (!(flags & 0x80)) {
                pending |= *s++ << shift;
                remain--;
                shift ^= 8;
                if (shift == 0) {
                    *d++ = pending;
                    pending = 0;
                }
                continue;
            }
            {
                s32 count = 3;
                u32 b = *s;
                u32 offset;
                if (ext) {
                    if (b & 0xe0) {
                        count = 1;
                    } else {
                        s++;
                        count = (b & 0xf) << 4;
                        if (b & 0x10) {
                            count = (count << 8) + (*s++ << 4) + 0x100;
                        }
                        count += 0x11;
                        b = *s;
                    }
                }
                count += b >> 4;
                offset = (((b & 0xf) << 8) | s[1]) + 1;
                s += 2;
                remain -= count;
                do {
                    /* distance from d, in bytes, of the byte to copy (0: not stored yet) */
                    u32 back = offset - (shift >> 3);
                    u32 h = d[-(s32)((back + 1) >> 1)];
                    pending |= ((back & 1) ? h >> 8 : h & 0xff) << shift;
                    shift ^= 8;
                    if (shift == 0) {
                        *d++ = pending;
                        pending = 0;
                    }
                } while (--count > 0);
            }
        }
    }
}

