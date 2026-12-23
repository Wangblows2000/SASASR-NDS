#include <nitro/types.h>

typedef struct {
    u8 id;
    u8 len;
    u8 _2[2];
    u8 *data;
} UnkElem_020de980;

typedef struct {
    u8 count;
    u8 _1[3];
    UnkElem_020de980 ent[16];
} UnkElems_020de980;

typedef struct {
    u16 len;           /* 0x00 */
    u8 _2[0x3c - 2];
    u16 flag;          /* 0x3c */
    u16 count;         /* 0x3e */
    u8 data[1];        /* 0x40 */
} UnkSrc_020de980;

#pragma thumb on
UnkElems_020de980 WM_GetOtherElements(UnkSrc_020de980 *s) {
    UnkElems_020de980 r;
    u8 *p;
    s32 i;
    u16 limit;
    u16 total;
    u8 n;

    if (s->flag != 0) {
        r.count = 0;
        return r;
    }
    r.count = s->count;
    n = *(volatile u8 *)&r.count;
    if (n == 0) {
        return r;
    }
    if (n > 16) {
        r.count = 16;
    }
    p = s->data;
    limit = s->len * 2 - 0x40;
    total = 0;
    for (i = 0; i < r.count; i++) {
        u16 sz;
        r.ent[i].id = p[0];
        r.ent[i].len = p[1];
        r.ent[i].data = p + 2;
        sz = r.ent[i].len + 2;
        total += sz;
        if (total > limit) {
            r.count = 0;
            return r;
        }
        p += sz;
    }
    return r;
}
#pragma thumb reset
