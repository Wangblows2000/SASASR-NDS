/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 sGameInfoList_mb_gameinfo[];
s32 OS_RestoreInterrupts();

void MB_SetSendVolatCallback(s32 p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    *(u32 *)((u8 *)sGameInfoList_mb_gameinfo + 0x14) = p0;
    *(u32 *)((u8 *)sGameInfoList_mb_gameinfo + 0x10) = p1;
    OS_RestoreInterrupts(t0, sGameInfoList_mb_gameinfo);
}

#pragma thumb reset
