#include <nitro/types.h>
#include "w187/sndcmd.h"

#pragma thumb on
s32 SND_CountReservedCommand(void) {
    W187SndCmd *p;
    s32 n;
    u32 e = OS_DisableInterrupts();
    n = 0;
    for (p = sWork_snd_command.resHead; p != NULL; p = p->next) {
        n++;
    }
    OS_RestoreInterrupts(e);
    return n;
}
#pragma thumb reset
