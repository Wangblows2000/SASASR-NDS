#include <nitro/types.h>
#include "w187/sndcmd.h"

#pragma thumb on
BOOL func_020d9610(u32 tag) {
    BOOL r;
    u32 e = func_020d83fc();
    if (tag > data_02129b64.tag) {
        if (tag - data_02129b64.tag < 0x80000000) r = FALSE; else r = TRUE;
    } else {
        if (data_02129b64.tag - tag < 0x80000000) r = TRUE; else r = FALSE;
    }
    func_020d8410(e);
    return r;
}
#pragma thumb reset
