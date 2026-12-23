/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 __global_destructor_chain[];

void __register_global_object(s32 p0, s32 p1, u8 *p2) {
    *(u32 *)p2 = *(u32 *)__global_destructor_chain;
    *(u32 *)((u8 *)p2 + 0x4) = p1;
    *(u32 *)((u8 *)p2 + 0x8) = p0;
    *(u32 *)__global_destructor_chain = (u32)p2;
}

#pragma thumb reset
