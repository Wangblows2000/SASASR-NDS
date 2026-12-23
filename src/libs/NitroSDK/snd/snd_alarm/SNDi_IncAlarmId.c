/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sCallbackTable_snd_alarm[];

void SNDi_IncAlarmId(s32 p0) {
    *(u8 *)((u8 *)((s32)sCallbackTable_snd_alarm + ((s32)p0 * 0xc)) + 0x8) = (*(u8 *)((u8 *)((s32)sCallbackTable_snd_alarm + ((s32)p0 * 0xc)) + 0x8) + 0x1);
}

#pragma thumb reset
