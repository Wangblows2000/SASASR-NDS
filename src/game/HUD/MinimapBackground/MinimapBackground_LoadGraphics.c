#include <nitro/types.h>
#include <w1/g2s.h>
#pragma thumb on
#pragma opt_propagation off
typedef struct UnkStruct_02006b80 { u8 unk0[0x24]; void *unk24; } UnkStruct_02006b80;
extern u32 sMinimapBgLayer;
void BgScreen_LoadVram(void *p, u32 mode);
#pragma always_inline on
static inline void SetBG2Control(int screenSize, int screenBase, int charBase) {
    W1_REG_DB_BG2CNT = (u16)((W1_REG_DB_BG2CNT & 0x43) | (screenSize << 14) | (screenBase << 8) | (charBase << 2));
}
void MinimapBackground_LoadGraphics(UnkStruct_02006b80 *self) {
    int screenBase = 3;
    int charBase = 0;
    SetBG2Control(1, screenBase, charBase);
    BgScreen_LoadVram(self->unk24, sMinimapBgLayer);
}
#pragma thumb reset
