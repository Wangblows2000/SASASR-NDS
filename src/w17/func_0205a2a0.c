#include <nitro/types.h>

typedef struct {
    u8 pad0[0x30];
    fx32 f30;
} UnkEntry_0205a2a0;

typedef struct {
    u8 pad0[0x34];
    UnkEntry_0205a2a0 *f34;
    u8 pad38[0x5c];
    s8 f94;
    u8 pad95[7];
    u32 f9c;
} UnkStruct_0205a2a0;

s32 func_02058c4c(UnkStruct_0205a2a0 *o);
void func_020596d4(fx32 *out, UnkStruct_0205a2a0 *o);
fx32 func_020ce1a4(fx32 a, fx32 b);
void func_020d916c(s32 mask, u32 v);

#pragma thumb on
s32 func_0205a2a0(UnkStruct_0205a2a0 *o) {
    fx32 t;
    s32 r = func_02058c4c(o);
    if (r != 0) {
        return r;
    }
    func_020596d4(&t, o);
    o->f9c = 0xffb0ff / (func_020ce1a4(o->f34->f30, t) >> 12);
    if (o->f9c < 0x10) {
        o->f9c = 0x10;
    } else if (o->f9c > 0xffff) {
        o->f9c = 0xffff;
    }
    func_020d916c(1 << o->f94, o->f9c);
    return 0;
}
#pragma thumb reset
