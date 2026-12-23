#include <nitro/types.h>
#include "w187/sndcmd.h"

#pragma thumb on
BOOL SND_IsFinishedCommandTag(u32 tag) {
    BOOL r;
    u32 e = OS_DisableInterrupts();
    if (tag > sWork_snd_command.tag) {
        if (tag - sWork_snd_command.tag < 0x80000000) r = FALSE; else r = TRUE;
    } else {
        if (sWork_snd_command.tag - tag < 0x80000000) r = TRUE; else r = FALSE;
    }
    OS_RestoreInterrupts(e);
    return r;
}
#pragma thumb reset
