#include <nitro/types.h>
#include "w187/sndcmd.h"

void OS_SpinWaitSysCycles(u32 n);

#pragma thumb on
W187SndCmd *SND_RecvCommandReply(u32 flags) {
    W187SndCmd *cmd;
    W187SndCmd *tail;
    u32 e = OS_DisableInterrupts();
    if (flags & 1) {
        while (SNDi_GetFinishedCommandTag() == sWork_snd_command.tag) {
            OS_RestoreInterrupts(e);
            OS_SpinWaitSysCycles(50);
            e = OS_DisableInterrupts();
        }
    } else if (SNDi_GetFinishedCommandTag() == sWork_snd_command.tag) {
        OS_RestoreInterrupts(e);
        return NULL;
    }
    cmd = sWaitingCommandListQueue[sWork_snd_command.rd];
    if (++sWork_snd_command.rd > 8) {
        sWork_snd_command.rd = 0;
    }
    tail = cmd;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    if (sWork_snd_command.freeTail != NULL) {
        sWork_snd_command.freeTail->next = cmd;
    } else {
        sWork_snd_command.freeHead = cmd;
    }
    sWork_snd_command.freeTail = tail;
    sWork_snd_command.count--;
    sWork_snd_command.tag++;
    OS_RestoreInterrupts(e);
    return cmd;
}
#pragma thumb reset
