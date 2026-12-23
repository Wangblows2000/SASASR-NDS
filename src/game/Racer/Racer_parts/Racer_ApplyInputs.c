// cc: dsi/1.2
#include <nitro/types.h>
#include "game/Racer/Racer.h"
#include "game/Camera/Camera.h"
#include "game/Race/GameMode.h"

typedef struct UnkStruct_02027294_obj UnkStruct_02027294_obj;

struct UnkStruct_02027294_obj {
    u8 pad0[0x20];
    s32 f20;
    void *f24;
};

#define F8(o) (*(u8 *)((u8 *)self + (o)))
#define F32(o) (*(s32 *)((u8 *)self + (o)))

#pragma thumb on
void Racer_ApplyInputs(void *self, u32 *p1, u8 a2, u8 a3, u8 a4, u8 a5, u8 a6, u8 a7, u8 a8, u8 a9, u8 a10)
{
    UnkStruct_02027294_obj *obj;

    if (!F8(0xc6c))
        a4 = 0;
    if (!F8(0xc6d))
        a9 = 0;
    if (!F8(0xc72))
        a10 = 0;
    if (!F8(0xc71))
        a8 = 0;
    F8(0x87d) = F8(0x870);
    F8(0x87e) = F8(0x848);
    F32(0x840) = *p1;
    F8(0x844) = a2;
    F8(0x845) = a3;
    F8(0x846) = a4;
    F8(0x858) = a6;
    F8(0x859) = a7;
    F8(0x848) = a8;
    if ((F8(0x870) = a9) != 0 || F8(0x87d))
        F32(0x880)++;
    else
        F32(0x880) = 0;
    F32(0x884) = 0;
    if (a10 != F8(0x866)) {
        obj = *(UnkStruct_02027294_obj **)((*(u8 * *)&gRace) + 0x48);
        if (obj->f24 == self && obj->f20 != 5 && obj->f20 != 1 && !F8(0xacc))
            CameraManager_ResetCurrent((u8 *)obj);
    }
    F8(0x866) = a10;
}
#pragma thumb reset
