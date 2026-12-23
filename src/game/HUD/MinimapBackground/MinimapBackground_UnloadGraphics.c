// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>
#include <w1/g2s.h>

#pragma thumb on

typedef struct UnkStruct_02006bb4 {
    u8 unk0[0x24];
    void *unk24;
} UnkStruct_02006bb4;

extern u32 sMinimapBgLayer;
void BgScreen_UnloadVram(void *p);

void MinimapBackground_UnloadGraphics(UnkStruct_02006bb4 *self) {
    switch (sMinimapBgLayer) {
    case 0:
    case 1:
        break;
    case 2:
        W1_GXS_SetVisiblePlane(W1_GXS_GetVisiblePlane() & ~4);
        break;
    case 3:
        W1_GXS_SetVisiblePlane(W1_GXS_GetVisiblePlane() & ~8);
        break;
    }
    BgScreen_UnloadVram(self->unk24);
}

#pragma thumb reset
