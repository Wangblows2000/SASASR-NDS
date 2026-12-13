#include <nitro/types.h>
#include "w187/sndcmd.h"

BOOL func_020d9748(void);
W187SndCmd *func_020d9718(void);
s32 func_020d9694(void);
void func_020d9700(void);

#pragma thumb on
W187SndCmd *func_020d941c(u32 flags) {
    W187SndCmd *cmd;
    if (!func_020d9748()) {
        return NULL;
    }
    cmd = func_020d9718();
    if (cmd != NULL) {
        return cmd;
    }
    if (!(flags & 1)) {
        return NULL;
    }
    if (func_020d9694() > 0) {
        do {
        } while (func_020d937c(0) != NULL);
        cmd = func_020d9718();
        if (cmd != NULL) {
            return cmd;
        }
    } else {
        func_020d94a4(1);
    }
    func_020d9700();
    do {
        func_020d937c(1);
        cmd = func_020d9718();
    } while (cmd == NULL);
    return cmd;
}
#pragma thumb reset
