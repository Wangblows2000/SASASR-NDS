#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 base; s32 pad4; u16 seq; } UnkStruct_020ad82c_e;
typedef struct {
    u8 pad0[0x50];
    u8 sub50[8];
    s32 unk58;
    u8 pad5c[4];
    s32 list;     /* 0x60 */
} UnkStruct_020ad82c;

s32 ArrayLength(s32);
UnkStruct_020ad82c_e *ArrayNth(s32, s32);
s32 gti2SNDiff(u16, s32);
void ArrayDeleteAt(s32, s32);
void gti2BufferShorten(void *, s32, s32);

BOOL gti2HandleESN(UnkStruct_020ad82c *o, s32 seq) {
    s32 i;
    s32 n;
    s32 base;
    n = ArrayLength(o->list);
    if (n == 0) return TRUE;
    for (i = 0; i < n; i++) {
        if (gti2SNDiff(ArrayNth(o->list, i)->seq, seq) >= 0) break;
    }
    if (i == 0) return TRUE;
    while (i--) {
        ArrayDeleteAt(o->list, i);
    }
    n = ArrayLength(o->list);
    if (n == 0) {
        o->unk58 = 0;
        return TRUE;
    }
    base = ArrayNth(o->list, 0)->base;
    for (i = 0; i < n; i++) {
        ArrayNth(o->list, i)->base -= base;
    }
    gti2BufferShorten(o->sub50, 0, base);
    return TRUE;
}

#pragma thumb reset
