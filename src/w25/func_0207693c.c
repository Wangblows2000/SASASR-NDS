// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 id;
    char name[0x4c];
    u32 flags;
} UnkStruct_0207693c_e;

typedef struct {
    u32 count;
    UnkStruct_0207693c_e e[1];
} UnkStruct_0207693c;

extern char data_0210d4d0[];

u32 func_02077cf8(const char *s);
s32 func_02077ba4(const char *a, const char *b, u32 n);

s32 func_0207693c(UnkStruct_0207693c *c) {
    s32 ret;
    s32 n;
    s32 hits;
    s32 i;
    ret = 0;
    hits = 0;
    n = c->count;
    if (n == 0) {
        return 5;
    }
    if ((u32)n > 0x40) {
        n = 0x40;
    }
    for (i = 0; i < n; i++) {
        if ((c->e[i].flags & 1) && c->e[i].id == func_02077cf8(data_0210d4d0)) {
            if (func_02077ba4(c->e[i].name, data_0210d4d0, func_02077cf8(data_0210d4d0)) == 0) {
                hits++;
            }
        }
    }
    if (hits > 1) {
        ret = 4;
    }
    if (hits == 0) {
        ret = 5;
    }
    return ret;
}

#pragma thumb reset
