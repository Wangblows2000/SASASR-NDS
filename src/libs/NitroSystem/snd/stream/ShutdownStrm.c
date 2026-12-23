/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndFreeAlarm();
extern u8 sStrmList[];
s32 NNS_FndRemoveListObject();

void ShutdownStrm(u8 *p0) {
    NNS_SndFreeAlarm(*(u32 *)((u8 *)p0 + 0x48));
    NNS_FndRemoveListObject(sStrmList, p0);
    *(u32 *)((u8 *)p0 + 0x2c) = (*(u32 *)((u8 *)p0 + 0x2c) & ~1);
}

#pragma thumb reset
