#include <nitro/types.h>

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 f31;
    u8 pad32[0xe];
} UnkEnt_0204f204;

typedef struct {
    u8 pad0[0x1300];
    s32 mode;
    u8 pad1304[0x40];
    s32 page;
} UnkStruct_0204f204;

#pragma thumb on
static inline UnkEnt_0204f204 *GetTable(UnkStruct_0204f204 *o) {
    if (o->mode == 0) {
        return (UnkEnt_0204f204 *)o;
    } else if (o->mode == 1) {
        return (UnkEnt_0204f204 *)((u8 *)o + 0x180);
    } else if (o->mode == 2) {
        return (UnkEnt_0204f204 *)((u8 *)o + 0x1180);
    }
    return NULL;
}

static inline s32 GetCount(UnkStruct_0204f204 *o) {
    switch (o->mode) {
    case 1:
        return 0x40;
    case 0:
    case 2:
        return 6;
    }
    return 0;
}

static inline s32 FindSel(UnkStruct_0204f204 *o) {
    UnkEnt_0204f204 *tab = GetTable(o);
    s32 n = GetCount(o);
    s32 i;
    for (i = 0; i < n; i++) {
        if (tab[i].f31 != 0) {
            return i;
        }
    }
    return -1;
}

s32 Leaderboards_GetOwnRow(UnkStruct_0204f204 *o) {
    s32 i = FindSel(o);
    if (i == -1) {
        return -1;
    }
    if (GetTable(o)[i].f30 == 0) {
        return -1;
    }
    if (o->mode == 1) {
        s32 lo = o->page * 6;
        s32 hi = (o->page + 1) * 6;
        if (i < lo) {
            return -1;
        }
        if (i >= hi) {
            return -1;
        }
        return i - lo;
    }
    return i;
}
#pragma thumb reset
