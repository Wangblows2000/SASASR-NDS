#include <nitro/types.h>

typedef struct {
    s32 id;
    u8 active;
    u8 pad5[0x3b];
} UnkSlot_0204e3c0;

typedef struct {
    u8 pad0[0x1ac];
    UnkSlot_0204e3c0 slots[64];
    u8 pad11ac[0x154];
    s32 f1300;
    u8 pad1304[0x24];
    u32 flags;
    u8 pad132c[9];
    u8 mode;
} UnkStruct_0204e3c0;

extern u8 *data_027e0064;
BOOL func_0207527c(void *);
void func_020753c8(void *, void *);
s32 func_0207534c(void *, void *);

static inline s32 w56_getid(void) {
    u8 buf[12];
    u8 *g = data_027e0064;
    s32 r;
    func_020753c8(g + 0x26c, buf);
    r = func_0207534c(g + 0x26c, buf);
    if (r == 0) {
        r = 0;
    } else if (r == -1) {
        r = 0;
    }
    return r;
}

static inline BOOL w56_match(UnkStruct_0204e3c0 *o) {
    if (o->mode == 1) {
        u32 i;
        for (i = 0; i < 64; i++) {
            if (o->slots[i].active != 0) {
                if (o->slots[i].id == w56_getid()) {
                    return TRUE;
                }
                return FALSE;
            }
        }
    }
    return FALSE;
}

#pragma thumb on
s32 func_0204e3c0(UnkStruct_0204e3c0 *o) {
    s32 st;
    BOOL ok = func_0207527c(data_027e0064 + 0x26c) != 0;
    if (ok) {
        st = o->f1300 + 1;
        if (st >= 3) {
            st = 0;
        }
        if (st == 0 && (o->flags & 1)) {
            st = 1;
        }
        if (st == 1) {
            if ((o->flags & 2) || o->mode == 0 || w56_match(o)) {
                st = 2;
            }
        }
    } else {
        st = 2;
    }
    return st;
}
#pragma thumb reset
