#include <nitro/types.h>
#include "libs/NitroSystem/g3d/glbstate.h"
#include "game/Menu/FrontEndScene.h"
#include "libs/NitroSDK/fx/fx_mtx33.h"
#include "libs/NitroSDK/fx/fx_mtx43.h"
#include "libs/NitroSDK/fx/fx_mtx44.h"

typedef struct UnkStruct_02126184_NNS_G3dGlbGetViewPort UnkStruct_02126184_NNS_G3dGlbGetViewPort;

struct UnkStruct_02126184_NNS_G3dGlbGetViewPort {
    u8 pad0[0x20];
    u32 val;
};

#define G_020c5f24(off) (*(u32 *)(NNS_G3dGlb + (off)))

#pragma thumb on
void NNS_G3dGlbInit(void)
{
    G_020c5f24(0x0) = 0x17101610;
    G_020c5f24(0x4) = 0;
    G_020c5f24(0x48) = 2;
    G_020c5f24(0x7c) = 0x32323232;
    G_020c5f24(0x90) = 0x60293130;
    G_020c5f24(0xa4) = 0x33333333;
    G_020c5f24(0xb8) = 0x002a1b19;
    MTX_Identity43_(NNS_G3dGlb + 0x4c);
    MTX_Identity44_(NNS_G3dGlb + 0x8);
    G_020c5f24(0x80) = 0x2d8b62d8;
    G_020c5f24(0x84) = 0x40000200;
    G_020c5f24(0x88) = 0x800001ff;
    G_020c5f24(0x8c) = 0xc0080000;
    G_020c5f24(0x94) = 0x4210c210;
    G_020c5f24(0x98) = 0x4210c210;
    G_020c5f24(0x9c) = 0x001f008f;
    G_020c5f24(0xa0) = 0xbfff0000;
    G_020c5f24(0xa8) = 0x00007fff;
    G_020c5f24(0xac) = 0x4000001f;
    G_020c5f24(0xb0) = 0x800003e0;
    G_020c5f24(0xb4) = 0xc0007c00;
    G_020c5f24(0xe0) = 0;
    G_020c5f24(0xe4) = 0;
    G_020c5f24(0xe8) = 0;
    MTX_Identity33_(NNS_G3dGlb + 0xbc);
    G_020c5f24(0xec) = 0x1000;
    G_020c5f24(0xf0) = 0x1000;
    G_020c5f24(0xf4) = 0x1000;
    G_020c5f24(0xf8) = 0;
    G_020c5f24(0xfc) = 0;
    G_020c5f24(0x248) = 0;
    G_020c5f24(0x244) = 0;
    G_020c5f24(0x240) = 0;
    G_020c5f24(0x254) = 0;
    G_020c5f24(0x24c) = 0;
    G_020c5f24(0x250) = 0x1000;
    G_020c5f24(0x25c) = 0;
    G_020c5f24(0x258) = 0;
    G_020c5f24(0x260) = (u32)-0x1000;
}

void NNS_G3dGlbGetViewPort(u32 *a, u32 *b, u32 *c, u32 *d) {
    if (a != NULL) {
        *a = (u8)(*(UnkStruct_02126184_NNS_G3dGlbGetViewPort *)&data_02126184).val;
    }
    if (b != NULL) {
        *b = (u8)((*(UnkStruct_02126184_NNS_G3dGlbGetViewPort *)&data_02126184).val >> 8);
    }
    if (c != NULL) {
        *c = (u8)((*(UnkStruct_02126184_NNS_G3dGlbGetViewPort *)&data_02126184).val >> 16);
    }
    if (d != NULL) {
        *d = (u8)((*(UnkStruct_02126184_NNS_G3dGlbGetViewPort *)&data_02126184).val >> 24);
    }
}

#pragma thumb reset

