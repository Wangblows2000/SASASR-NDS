#include <nitro/types.h>
#include <w6/table.h>

#pragma thumb on

extern u8 *data_027e0064;
BOOL func_02013dfc(void *, u32);

static inline u8 GetFlag_02020820(UnkGroup_0201fc08 *g, u32 i) {
    if (i < g->f0) {
        return g->e[i].f10;
    }
    return 0;
}

static inline u32 GetF8_02020820(UnkGroup_0201fc08 *g, u32 i) {
    if (i < g->f0) {
        return g->e[i].f8;
    }
    return 0;
}

u32 func_02020820(UnkStruct_0201fc08 *p) {
    if (p->f33c < 3) {
        return 0;
    }
    if (!GetFlag_02020820(&p->g[0], 0)) {
        return 0;
    }
    if (GetF8_02020820(&p->g[2], 0) != 0) {
        return 0;
    }
    if (func_02013dfc(data_027e0064 + 0x174, p->f340)) {
        return 0;
    }
    if (p->f340 < 2) {
        return 250;
    }
    if (p->f340 < 4) {
        return 500;
    }
    return 750;
}

#pragma thumb reset
