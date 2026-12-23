/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 sWork_snd_command[];
s32 OS_RestoreInterrupts();

s32 AllocCommand(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)sWork_snd_command;
    if (t1 == 0) {
        OS_RestoreInterrupts(t0, sWork_snd_command);
        return 0;
    }
    s32 t2 = *(u32 *)t1;
    *(u32 *)sWork_snd_command = t2;
    if (t2 == 0) {
        *(u32 *)((u8 *)sWork_snd_command + 0x10) = 0;
    }
    OS_RestoreInterrupts(t0);
    return t1;
}

#pragma thumb reset
