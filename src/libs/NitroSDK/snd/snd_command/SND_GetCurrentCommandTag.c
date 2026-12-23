/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 sWork_snd_command[];
s32 OS_RestoreInterrupts();

s32 SND_GetCurrentCommandTag(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 v1;
    if (*(u32 *)((u8 *)sWork_snd_command + 0x8) == 0) {
        v1 = *(u32 *)((u8 *)sWork_snd_command + 0x4);
    } else {
        v1 = *(u32 *)((u8 *)sWork_snd_command + 0x20);
    }
    OS_RestoreInterrupts(t0);
    return v1;
}

#pragma thumb reset
