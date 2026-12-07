#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_020418cc_sub;

void func_02041920(u8 *o);
void func_02041e74(u8 *o);
void func_02042a94(u32 x);
void func_020d5208(const void *src, void *dst, u32 n);

void func_020418cc(u8 *o)
{
    UnkStruct_020418cc_sub *p;
    func_02041920(o);
    p = ((UnkStruct_020418cc_sub **)(o + 8))[o[0xd5]];
    if (o[0xd4] != 0) {
        func_020d5208(p->a[2], p->a[1 - p->c0], 0x40);
        p->c0 = 1 - p->c0;
    }
    func_02041e74(o);
    func_02042a94(*(u32 *)(o + 0x3f8));
}

#pragma thumb reset
