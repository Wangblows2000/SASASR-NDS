#include <nitro/types.h>
#include "w187/sndcmd.h"

BOOL IsCommandAvailable(void);
W187SndCmd *AllocCommand(void);
s32 SND_CountWaitingCommand(void);
void RequestCommandProc(void);

#pragma thumb on
W187SndCmd *SND_AllocCommand(u32 flags) {
    W187SndCmd *cmd;
    if (!IsCommandAvailable()) {
        return NULL;
    }
    cmd = AllocCommand();
    if (cmd != NULL) {
        return cmd;
    }
    if (!(flags & 1)) {
        return NULL;
    }
    if (SND_CountWaitingCommand() > 0) {
        do {
        } while (SND_RecvCommandReply(0) != NULL);
        cmd = AllocCommand();
        if (cmd != NULL) {
            return cmd;
        }
    } else {
        SND_FlushCommand(1);
    }
    RequestCommandProc();
    do {
        SND_RecvCommandReply(1);
        cmd = AllocCommand();
    } while (cmd == NULL);
    return cmd;
}
#pragma thumb reset
