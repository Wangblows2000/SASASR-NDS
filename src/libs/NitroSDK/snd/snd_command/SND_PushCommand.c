#include <nitro/types.h>
#include "w187/sndcmd.h"

#pragma thumb on

/* Appends cmd to the reserve list. The tail store is written in both arms: the
 * compiler merges it, and the extra use keeps the work pointer live over the join. */
void SND_PushCommand(W187SndCmd *cmd) {
    u32 e = OS_DisableInterrupts();
    if (sWork_snd_command.resTail == NULL) {
        sWork_snd_command.resHead = cmd;
        sWork_snd_command.resTail = cmd;
    } else {
        sWork_snd_command.resTail->next = cmd;
        sWork_snd_command.resTail = cmd;
    }
    cmd->next = NULL;
    OS_RestoreInterrupts(e);
}

#pragma thumb reset
