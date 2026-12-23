#include <nitro/types.h>

typedef struct {
    u8 _0[0xac];
    u8 state;
    u8 _ad[0x24 - 1];
} UnkEnt_020dc1c8;

typedef struct {
    u8 _0[0x2fc];
    s32 last;     /* 0x2fc */
    u8 _300[0x30c - 0x300];
    s32 mask;     /* 0x30c */
} UnkStruct_020dc1c8;

s32 MATH_CountLeadingZerosFunc(u32 x);
BOOL WBTi_MakeResponse(UnkStruct_020dc1c8 *o, s32 idx, u32 a, u32 b, u32 type, u32 flag);

static inline void Scan(UnkStruct_020dc1c8 *o, s32 mask, u32 a, u32 b, u32 type, u32 flag, BOOL *r) {
    s32 low;
    s32 i;

    if (!((1 << o->last) & o->mask)) {
        o->last = 31 - MATH_CountLeadingZerosFunc(o->mask);
    }
    low = ~mask & (mask - 1);
    i = o->last;
    do {
        i++;
        if ((1 << i) > mask) {
            i = 32 - MATH_CountLeadingZerosFunc(low);
        }
        if (o->mask & (1 << i)) {
            if (((UnkEnt_020dc1c8 *)((u8 *)o + i * 0x24))->state == type) {
                *r = WBTi_MakeResponse(o, i, a, b, type, flag);
            }
            if (*r) {
                o->last = i;
            }
        }
    } while (i != o->last);
}

#pragma thumb on
BOOL WBTi_MakeBlockResponse(UnkStruct_020dc1c8 *o, u32 a, u32 b) {
    s32 mask = o->mask;
    BOOL r = FALSE;

    if (mask != 0) {
        Scan(o, mask, a, b, 4, 0, &r);
    }
    if (!r && mask != 0) {
        Scan(o, mask, a, b, 6, 1, &r);
    }
    return r;
}
#pragma thumb reset
