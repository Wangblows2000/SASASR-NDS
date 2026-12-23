#include <nitro/types.h>
#include "engine/Graphics/G3dState.h"
#include "engine/Graphics/Display.h"
#include "engine/Model/Model.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_mtx43.h"
#include "libs/NitroSDK/fx/fx_mtx44.h"
#include "libs/NitroSystem/g3d/gecom.h"

typedef struct UnkStruct_027e009c_G3dState_Init UnkStruct_027e009c_G3dState_Init;
typedef struct UnkStruct_027e011c_G3dState_Init UnkStruct_027e011c_G3dState_Init;

struct UnkStruct_027e009c_G3dState_Init {
    u32 unk0;
    u32 unk4;
    u8 unk8[0x40];
    u32 unk48;
    u32 unk4c;
    u32 unk50;
};

struct UnkStruct_027e011c_G3dState_Init {
    u32 unk0;
    u32 unk4;
    u8 unk8[0x24];
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    s32 unk64;
};

#pragma thumb on

void G3dState_Init(void) {
    (*(UnkStruct_027e009c_G3dState_Init *)&gG3dState).unk0 = 0x33101610;
    (*(UnkStruct_027e009c_G3dState_Init *)&gG3dState).unk4 = 0;
    (*(UnkStruct_027e009c_G3dState_Init *)&gG3dState).unk48 = 2;
    (*(UnkStruct_027e009c_G3dState_Init *)&gG3dState).unk50 = 0x1b193217;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk4 = 0x2d8b62d8;
    (*(UnkStruct_027e009c_G3dState_Init *)&gG3dState).unk4c = 0x7fff;
    MTX_Identity43_(((u8 *)&data_027e00f0));
    MTX_Identity44_(((u8 *)&data_027e00a4));
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk2c = 0;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk30 = 0;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk34 = 0;
    MTX_Identity33_(data_027e0124);
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk38 = 0x1000;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk3c = 0x1000;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk40 = 0x1000;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk4c = 0;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk48 = 0;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk44 = 0;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk58 = 0;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk50 = 0;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk54 = 0x1000;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk60 = 0;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk5c = 0;
    (*(UnkStruct_027e011c_G3dState_Init *)&data_027e011c).unk64 = -0x1000;
}

void G3dState_Flush(void) {
    if (*(u32 *)((u8 *)((u8 *)&data_027e011c) + 0x68) != 0) {
        NNS_G3dGeBufferOP_N(*(u32 *)((u8 *)&gG3dState), (const u32 *)((u8 *)((u8 *)&gG3dState) + 0x4), 0x30);
        *(u32 *)((u8 *)((u8 *)&data_027e011c) + 0x68) = 0;
        return;
    }
    NNS_G3dGeBufferOP_N(*(u32 *)((u8 *)((u8 *)&gG3dState) + 0x50), (const u32 *)((u8 *)data_027e00ec + 0x4), 0x1c);
}

#pragma thumb reset

