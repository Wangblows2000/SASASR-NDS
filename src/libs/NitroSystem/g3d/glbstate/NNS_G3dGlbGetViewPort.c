#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x20];
    u32 val;
} UnkStruct_02126184;

extern UnkStruct_02126184 data_02126184;

void NNS_G3dGlbGetViewPort(u32 *a, u32 *b, u32 *c, u32 *d) {
    if (a != NULL) {
        *a = (u8)data_02126184.val;
    }
    if (b != NULL) {
        *b = (u8)(data_02126184.val >> 8);
    }
    if (c != NULL) {
        *c = (u8)(data_02126184.val >> 16);
    }
    if (d != NULL) {
        *d = (u8)(data_02126184.val >> 24);
    }
}

#pragma thumb reset
