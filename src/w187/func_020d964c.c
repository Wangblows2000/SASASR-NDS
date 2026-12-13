#include <nitro/types.h>
#include "w187/sndcmd.h"

#pragma thumb on
s32 func_020d964c(void) {
    W187SndCmd *p;
    s32 n;
    u32 e = func_020d83fc();
    n = 0;
    for (p = data_02129b64.freeHead; p != NULL; p = p->next) {
        n++;
    }
    func_020d8410(e);
    return n;
}
#pragma thumb reset
