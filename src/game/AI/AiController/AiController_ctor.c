#include <nitro/types.h>
typedef struct { fx32 x, y, z; } VecFx32;
typedef struct { u8 pad0[0x69c]; u32 f69c; } UnkStruct_02019530_owner;
typedef struct { u8 pad0[0xb14]; u32 fb14; } UnkStruct_027e0064;
typedef struct {
    void *vt;
    UnkStruct_02019530_owner *owner;
    VecFx32 v8;
    VecFx32 v14;
    u8 pad20[0x44 - 0x20];
    s32 f44;
    u32 f48;
    u8 b4c;
    u8 pad4d[3];
    u32 f50;
    VecFx32 v54;
    u32 f60;
    u32 f64;
    fx32 f68;
    fx32 f6c;
    u32 f70;
    u8 b74;
    u8 pad75[3];
    u32 f78;
    u32 f7c;
    u32 f80;
    u8 b84;
    u8 pad85[7];
    u32 f8c;
    u8 b90;
    u8 pad91[3];
    u32 f94;
    u8 b98;
} UnkStruct_02019530;
extern u8 AiController_vtable[];
extern UnkStruct_027e0064 *gGameData;
void AiController_SetDifficulty(UnkStruct_02019530 *p, u32 v);

#pragma thumb on
UnkStruct_02019530 *AiController_ctor(UnkStruct_02019530 *p, UnkStruct_02019530_owner *owner) {
    p->v8.x = 0;
    p->vt = AiController_vtable;
    p->f44 = -1;
    p->b4c = 0;
    p->v8.y = 0;
    p->v8.z = 0;
    p->v14.x = 0;
    p->v14.y = 0;
    p->v14.z = 0;
    p->v54.x = 0;
    p->v54.y = 0;
    p->v54.z = 0;
    p->f48 = 0;
    p->f50 = 0;
    p->f60 = 0;
    p->owner = owner;
    p->f64 = owner->f69c;
    p->b74 = 0;
    p->f68 = 0x1000;
    p->f6c = 0x1000;
    p->f70 = 0x23;
    p->f80 = 0x55555555;
    p->b84 = 0;
    p->f8c = 1;
    p->b74 = 0;
    p->b90 = 1;
    p->f94 = 0;
    p->b98 = 0;
    p->f78 = 0;
    p->f7c = 0;
    AiController_SetDifficulty(p, gGameData->fb14);
    return p;
}
#pragma thumb reset
