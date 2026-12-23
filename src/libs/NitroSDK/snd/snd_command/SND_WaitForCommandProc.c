#include <nitro/types.h>
#include "w187/sndcmd.h"

BOOL SND_IsFinishedCommandTag(u32 tag);
void RequestCommandProc(void);

#pragma thumb on
void SND_WaitForCommandProc(u32 tag) {
    if (SND_IsFinishedCommandTag(tag)) {
        return;
    }
    while (SND_RecvCommandReply(0) != NULL) {
    }
    if (SND_IsFinishedCommandTag(tag)) {
        return;
    }
    RequestCommandProc();
    if (SND_IsFinishedCommandTag(tag)) {
        return;
    }
    do {
        SND_RecvCommandReply(1);
    } while (!SND_IsFinishedCommandTag(tag));
}
#pragma thumb reset
