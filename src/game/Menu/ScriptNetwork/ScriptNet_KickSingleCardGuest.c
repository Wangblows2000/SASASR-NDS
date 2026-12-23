/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetMultibootParent();
s32 MultibootParent_KickChild();

void ScriptNet_KickSingleCardGuest(void) {
    s32 t0 = NetManager_GetMultibootParent(*(u32 *)data_027e018c);
    if (t0 != 0) {
        s32 t1 = NetManager_GetMultibootParent(*(u32 *)data_027e018c);
        MultibootParent_KickChild(t1, 1);
    }
}

#pragma thumb reset
