/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetHeap_Free();
s32 Heap_Free();
extern u8 sMultibootParent[];

s32 MultibootParent_dtor(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x2c);
    if (t0 != 0) {
        NetHeap_Free(*(u32 *)((u8 *)p0 + 0x34), t0);
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x30);
    if (t1 != 0) {
        if (t1 != 0) {
            Heap_Free(3, t1);
            *(u32 *)((u8 *)p0 + 0x30) = 0;
        }
    }
    if ((s32)p0 == *(u32 *)sMultibootParent) {
        *(u32 *)sMultibootParent = 0;
    }
    return (s32)p0;
}

#pragma thumb reset
