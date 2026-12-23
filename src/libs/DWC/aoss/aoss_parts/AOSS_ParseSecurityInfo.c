// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "base.h"

typedef struct W60Ctx_020771f0 W60Ctx_020771f0;
typedef struct W60Obj_020771f0 W60Obj_020771f0;
typedef struct W60Opt_020771f0 W60Opt_020771f0;

struct W60Opt_020771f0 {
    u8 type;      /* 0x00 */
    u8 pad1;
    u16 len;      /* 0x02 */
};

struct W60Obj_020771f0 {
    u8 pad0[8];
    u8 a[0x130];   /* 0x008 */
    u8 b[0x130];   /* 0x138 */
    u8 c[0x70];    /* 0x268 */
    u8 d[0x78];    /* 0x2d8 */
};

struct W60Ctx_020771f0 {
    u8 pad0[0x30];
    u32 flags;     /* 0x30 */
};

#pragma thumb on

extern u8 kAossSectionTypes[];
extern W60Ctx_020771f0 sAossState;
u32 AOSS_NToHs(u16 v);
s32 AOSS_ParseWepSection(W60Opt_020771f0 *p, u8 *o);
s32 AOSS_ParsePskSection(W60Opt_020771f0 *p, u8 *o);
s32 AOSS_unk_020771c0(W60Opt_020771f0 *p, u8 *o);

s32 AOSS_ParseSecurityInfo(s32 idx, W60Opt_020771f0 *p, s32 len, W60Obj_020771f0 *base, u8 *extra) {
    u32 flags = 0;
    s32 total;
    s32 n;
    s32 r;
    W60Obj_020771f0 *obj;
    W60Opt_020771f0 *hdr;

    if (len <= 0) {
        return -2;
    }
    do {
        hdr = p;
        if (hdr->type == kAossSectionTypes[idx]) {
            goto found;
        }
        n = AOSS_NToHs(p->len) + 4;
        len -= n;
        p = (W60Opt_020771f0 *)((u8 *)p + n);
    } while (len > 0);
    return -4;
found:
    p = (W60Opt_020771f0 *)((u8 *)p + 4);
    total = AOSS_NToHs(hdr->len);
    obj = &base[idx];
    do {
        switch (p->type) {
        case 3:
            r = AOSS_ParseWepSection(p, obj->a);
            flags |= 1;
            break;
        case 4:
            r = AOSS_ParseWepSection(p, obj->b);
            flags |= 2;
            break;
        case 5:
            r = AOSS_ParsePskSection(p, obj->c);
            flags |= 4;
            break;
        case 6:
            r = AOSS_ParsePskSection(p, obj->d);
            flags |= 8;
            break;
        case 10:
            r = AOSS_unk_020771c0(p, extra + (idx + 3) * 0x80);
            break;
        default:
            r = -3;
            break;
        }
        if (r != 0) {
            return r;
        }
        n = AOSS_NToHs(p->len) + 4;
        total -= n;
        p = (W60Opt_020771f0 *)((u8 *)p + n);
    } while (total > 0);
    sAossState.flags |= flags;
    return 0;
}

#pragma thumb reset
