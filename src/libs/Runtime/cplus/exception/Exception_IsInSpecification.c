#include <nitro/types.h>

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u8 *fc;
} UnkSpec_020ea028;

typedef struct {
    s32 offset;
    s32 f4;
} UnkMatch_020ea028;

BOOL __throw_catch_compare(u32 a, u32 b, void *offset);

#pragma thumb on

/* Unaligned little-endian word. */
static inline u32 ReadU32_020ea028(const u8 *p) {
    u32 v = p[3] << 24;
    v |= (p[0] | (p[1] << 8)) | (p[2] << 16);
    return v;
}

/* Exception specification test: TRUE if type a is in the list of f0 type pointers at fc. */
BOOL Exception_IsInSpecification(u32 a, UnkSpec_020ea028 *s) {
    u8 *p;
    u32 i;
    for (i = 0, p = s->fc; i < s->f0; i++, p += 4) {
        UnkMatch_020ea028 m;
        if (__throw_catch_compare(a, ReadU32_020ea028(p), &m)) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
