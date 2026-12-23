/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetMultibootParent();
s32 MultibootParent_GetChildInfo();
extern u8 gRaceResults[];
s32 RaceResults_SetOpponentName();

void ScriptNet_StoreSingleCardGuestName(void) {
    s32 t0 = NetManager_GetMultibootParent(*(u32 *)data_027e018c);
    if (t0 != 0) {
        s32 t1 = NetManager_GetMultibootParent(*(u32 *)data_027e018c);
        s32 t2 = MultibootParent_GetChildInfo(t1, 1);
        if (t2 != 0) {
            RaceResults_SetOpponentName(*(u32 *)gRaceResults, (t2 + 0x2));
        }
    }
}

#pragma thumb reset
