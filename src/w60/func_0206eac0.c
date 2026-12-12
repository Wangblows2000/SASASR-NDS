#include <nitro/types.h>
#include <w60/blk10.h>

#pragma thumb on

typedef struct {
    u8 mode : 4;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 busy : 1;
    u8 b7 : 1;
} W60Flags_d0c;

u8 func_0206fb88(void);
s32 func_0206e2f4(W60Ent *e);
s32 func_0206fb4c(W60Ent *e);
s32 func_020e392c(const void *a, const void *b, u32 n);

static inline s32 Release_0206eac0(u8 *o, s32 n, s32 *ret) {
    s32 k = 0;
    s32 j;
    for (j = 0; j < n; j++) {
        if (((W60Blk10Head *)o)->slot[j].hi == 1) {
            if (k == 0) {
                ((W60Blk10Head *)o)->slot[j].hi = 0;
                *ret = ((W60Blk10Head *)o)->slot[j].type;
            }
            k++;
        }
    }
    return k;
}

u8 func_0206eac0(u8 *o) {
    W60Ent *e;
    s32 ret;
    s32 cnt;
    u8 n;
    s32 i;
    e = &((W60Blk10Head *)o)->ent[o[0xd13]];
    cnt = 0;
    ret = 0;
    n = func_0206fb88();

    if (!((W60Flags_d0c *)(o + 0xd0c))->busy) {
        if (e->len == 0x20) {
            ret = func_0206e2f4(e);
            if (ret > 0) {
                cnt++;
            } else {
                ret = cnt;
            }
        } else if (e->len == 8) {
            ret = func_0206fb4c(e);
            if (ret != 0) {
                cnt++;
            } else {
                ret = cnt;
            }
        }
        for (i = 0; i < n; i++) {
            if (e->len == ((W60Blk10Head *)o)->slot[i].len &&
                func_020e392c(e->data, ((W60Blk10Head *)o)->slot[i].data, e->len) == 0) {
                if (cnt == 0) {
                    ret = ((W60Blk10Head *)o)->slot[i].type;
                } else {
                    ((W60Blk10Head *)o)->slot[i].hi = 1;
                    ((W60Flags_d0c *)(o + 0xd0c))->busy = 1;
                }
                cnt++;
            }
        }
    } else {
        i = cnt;
        for (; cnt < n; cnt++) {
            if (((W60Blk10Head *)o)->slot[cnt].hi == 1) {
                if (i == 0) {
                    ((W60Blk10Head *)o)->slot[cnt].hi = 0;
                    ret = ((W60Blk10Head *)o)->slot[cnt].type;
                }
                i++;
            }
        }
        if (i == 1) {
            ((W60Flags_d0c *)(o + 0xd0c))->busy = 0;
        }
    }
    return ret;
}

#pragma thumb reset
