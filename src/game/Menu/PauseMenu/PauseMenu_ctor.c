// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 f10;
    u8 f11;
    u32 f14;
    u32 f18;
    u32 f1c;
    u8 pad20[0x30 - 0x20];
    u32 f30;
    u8 f34;
    u32 f38;
} UnkStruct_020082f0;

extern u32 gScreenManager;
void ScreenManager_EnableUi(u32 a);

#pragma thumb on
UnkStruct_020082f0 *PauseMenu_ctor(UnkStruct_020082f0 *s) {
    s->f34 = 0;
    s->f0 = 0;
    s->f4 = 0;
    s->f8 = 0;
    s->fc = 0;
    s->f10 = 0;
    s->f11 = 0;
    s->f14 = 0;
    s->f18 = 0;
    s->f1c = 0;
    s->f30 = 0;
    s->f38 = 0;
    ScreenManager_EnableUi(gScreenManager);
    return s;
}
#pragma thumb reset
