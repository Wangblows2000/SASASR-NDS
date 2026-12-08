#include <nitro/types.h>

typedef struct {
    s32 f0;
    u16 f4;
    s32 f8;
    u8 fc[0x20c - 0xc];
    u8 f20c;
    u8 f20d;
    u8 f20e;
    u8 f20f;
    u8 f210[0x10];
    u8 pad220[0x320 - 0x220];
    s32 f320;
    u8 pad324[0x330 - 0x324];
    s32 f330;
    s32 f334;
    s32 f338;
    s32 f33c;
    s32 f340;
    u8 f344;
} Obj_02005f88;

extern u8 data_021145d0;

s32 func_020d6784(void);
void func_020d0b5c(void *, u32);
void func_020c95f8(u16);
s32 func_020c9ea0(u32);
s32 func_020c9580(void);
void func_020c9604(u16);
BOOL func_0200626c(Obj_02005f88 *, void *, s32, s32);

#pragma thumb on

static inline BOOL Sync_02005f88(Obj_02005f88 *o)
{
    u32 buf;

    if (*(volatile u8 *)&o->f20c == 0 || o->f20d != 0) {
        return FALSE;
    }
    if (!func_0200626c(o, &buf, 0, 4)) {
        return FALSE;
    }
    while (*(volatile u8 *)&o->f20d != 0) {
    }
    return TRUE;
}

static inline BOOL Check_02005f88(Obj_02005f88 *o)
{
    if (data_021145d0) {
        return TRUE;
    }
    return o->f20e;
}

Obj_02005f88 *func_02005f88(Obj_02005f88 *o, u8 mode)
{
    u8 i;

    o->f0 = -3;
    o->f4 = 0;
    o->f8 = 0;
    o->f20c = 0;
    o->f20d = 0;
    o->f20e = 0;
    o->f20f = 0;
    o->f320 = 0;
    o->f330 = 0;
    o->f334 = 0;
    o->f338 = 0;
    o->f33c = 0;
    o->f340 = 0;
    o->f344 = mode;
    if (o->f344 != 0) {
        return o;
    }
    o->f0 = func_020d6784();
    if (o->f0 == -3) {
        return o;
    }
    o->f4 = o->f0;
    func_020d0b5c(o->fc, 0xa001);
    for (i = 0; i < 0x10; i++) {
        o->f210[i] = i * 3;
    }
    func_020c95f8(o->f4);
    if (o->f20c == 0) {
        o->f20c = func_020c9ea0(0x1001) != 0;
    }
    if (o->f20c == 0) {
        o->f344 = 1;
        o->f8 = func_020c9580();
        o->f20e = 1;
    }
    func_020c9604(o->f4);
    if (o->f20c != 0) {
        if (!Sync_02005f88(o) || Check_02005f88(o)) {
            o->f20c = 0;
        }
    }
    return o;
}

#pragma thumb reset
