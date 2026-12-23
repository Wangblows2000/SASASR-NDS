#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
} UnkBits_0206fa00;

typedef struct {
    u8 pad0[0xb];
    UnkBits_0206fa00 bits;  /* 0x0b */
    u8 padc[4];
    s32 err;                /* 0x10 */
    u8 kind;                /* 0x14 */
    u8 sub;                 /* 0x15 */
    u8 state;               /* 0x16 */
    u8 pad17[0xb];
    u8 subOverride;         /* 0x22 */
} UnkStruct_0206fa00;

s32 DWCi_AC_GetConnectErrorCode(UnkStruct_0206fa00 *p) {
    u32 v = p->subOverride;
    u8 m;
    s32 r;
    if (v == 0) {
        v = p->sub;
    }
    m = v;
    r = p->state;
    if ((u32)r < 10) {
        if (p->kind == 3) {
            r = -0xc79c - m;
        } else if (p->kind == 4) {
            r = -0xc800 - m;
        } else {
            r = -0xc864 - m;
        }
    } else if ((u32)r < 13) {
        r = -0xcb20 - m;
    } else {
        r = p->err;
        if (r == 0) {
            r = -0xc350 - m;
        } else if (p->bits.hi == 1) {
            r = -0xcddc - m;
        } else if (r == -1) {
            r = -0xcb84 - m;
        } else if (r == -2) {
            r = -0xcbe8 - m;
        } else if (r == -3) {
            r = -0xcc4c - m;
        } else if (r == -4) {
            r = -0xcf08 - m;
        } else if (r == -5) {
            r = -0xcf6c - m;
        } else if (r == -6) {
            r = -0xcfd0 - m;
        }
    }
    return r;
}

#pragma thumb reset
