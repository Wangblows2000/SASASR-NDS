#include <nitro/types.h>
#pragma thumb on
extern u8 Racer_vtable[];
void Vehicle_ctor(void *);
void MinimapItem_ctor(void *);
u8 *Racer_ctor(u8 *p) {
    Vehicle_ctor(p);
    *(u32 *)p = (u32)Racer_vtable;
    *(s32 *)(p + 0x668) = 0;
    *(s32 *)(p + 0x670) = 0x7d0000;
    *(s32 *)(p + 0x674) = 0;
    *(s32 *)(p + 0x678) = 2;
    *(s32 *)(p + 0x67c) = 0;
    *(s32 *)(p + 0x684) = 0x7d0000;
    *(s32 *)(p + 0x688) = 0;
    *(s32 *)(p + 0x68c) = 2;
    *(s32 *)(p + 0x694) = 0x7d0000;
    *(s32 *)(p + 0x698) = 0;
    *(s32 *)(p + 0x74c) = -1;
    *(s32 *)(p + 0x750) = -1;
    *(s32 *)(p + 0x754) = -1;
    *(s32 *)(p + 0x758) = -1;
    *(s32 *)(p + 0x75c) = -1;
    MinimapItem_ctor(p + 0x7e8);
    return p;
}
#pragma thumb reset
