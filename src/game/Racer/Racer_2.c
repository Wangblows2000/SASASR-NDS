#include <nitro/types.h>
#include "game/Racer/Racer.h"
#include "game/HUD/MinimapItem.h"
#include "game/Physics/Vehicle.h"

typedef struct Obj_02018784_Vehicle_ctor Obj_02018784_Vehicle_ctor;

#pragma thumb on
u32 Character_GetRival(u32 a) {
    u32 i;
    for (i = 0; i < 20; i++) {
        if (a == kRivals[i * 2]) return data_020ec3f8[i * 2];
    }
    return 0;
}

u8 *Racer_ctor(u8 *p) {
    Vehicle_ctor((Obj_02018784_Vehicle_ctor *)p);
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

