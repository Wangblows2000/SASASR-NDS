#include <nitro/types.h>

#pragma thumb on

extern u8 iSAL1_Item_vtable[];

void iSAL1_Item_ctorId(u8 *o, s32 a) {
    *(void **)o = iSAL1_Item_vtable;
    *(s32 *)(o + 0x24) = a;
    *(u8 *)(o + 4) = 0;
    *(s32 *)(o + 0x2c) = 0;
}

#pragma thumb reset
