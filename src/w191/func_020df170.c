#include <nitro/types.h>

typedef struct {
    u32 mask;
    u16 f4;
    u16 f6;
    u8 _8[0x1c - 8];
} UnkParam_020df170;

void func_020d5074(u32 data, void *dst, u32 size);
s32 func_020df124(void *cb, const void *param);

#pragma thumb on
s32 func_020df170(void *cb, u16 a) {
    UnkParam_020df170 p;

    func_020d5074(0, &p, 0x1c);
    p.mask = 3;
    p.f4 = a;
    p.f6 = a;
    return func_020df124(cb, &p);
}
#pragma thumb reset
