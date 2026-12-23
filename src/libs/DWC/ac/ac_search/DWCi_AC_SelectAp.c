#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} W60Rec_02070718;

typedef struct {
    u8 mode : 4;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
} W60Bits_02070718;

typedef struct {
    u8 pad0[0x444];
    W60Rec_02070718 rec[11];    /* 0x444 */
    u8 ent[11][0xc0];           /* 0x470 */
    u8 padcb0[0xd0c - 0xcb0];
    W60Bits_02070718 bits;      /* 0xd0c */
    u8 padd0d;
    u8 fd0e;                    /* 0xd0e */
    u8 padd0f[3];
    u8 n;                       /* 0xd12 */
    u8 cur;                     /* 0xd13 */
} W60Blk10_02070718;

void DWCi_AC_SetError(s32 st);
BOOL DWCi_AC_unk_0206e368(void *e);
s32 WCM_EndSearchAsync(void);

s32 DWCi_AC_SelectAp(W60Blk10_02070718 *o, s32 st) {
    u8 i;
    u8 n;

    if (st == 0x11) {
        return st;
    }
    n = o->n;
    for (i = 0; i < n; i++) {
        if (o->rec[i].f0 == 0) {
            break;
        }
    }
    if (st == 6) {
        if (n == i) {
            if (i == 0) {
                DWCi_AC_SetError(5);
            } else {
                DWCi_AC_SetError(6);
            }
            return 0x11;
        }
    } else {
        if (n == 0) {
            return st;
        }
        if (n == i) {
            return st;
        }
        if (o->bits.b5 == 1 && o->rec[i].f2 < 0x14) {
            return st;
        }
        if (o->rec[i].f1 >= 7 && o->rec[i].f1 <= 10) {
            return st;
        }
        if (o->bits.b7 == 1 && DWCi_AC_unk_0206e368(o->ent[i]) == 0) {
            return st;
        }
    }
    o->cur = i;
    if (WCM_EndSearchAsync() != 1) {
        o->fd0e = st;
        st = 7;
    }
    return st;
}

#pragma thumb reset
