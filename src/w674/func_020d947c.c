#include <nitro/types.h>
#include "w187/sndcmd.h"

#pragma thumb on

/* Appends cmd to the reserve list. The tail store is written in both arms: the
 * compiler merges it, and the extra use keeps the work pointer live over the join. */
void func_020d947c(W187SndCmd *cmd) {
    u32 e = func_020d83fc();
    if (data_02129b64.resTail == NULL) {
        data_02129b64.resHead = cmd;
        data_02129b64.resTail = cmd;
    } else {
        data_02129b64.resTail->next = cmd;
        data_02129b64.resTail = cmd;
    }
    cmd->next = NULL;
    func_020d8410(e);
}

#pragma thumb reset
