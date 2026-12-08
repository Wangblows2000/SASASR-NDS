#include <nitro/types.h>
#include "w36/ht.h"

#pragma thumb on

BOOL func_020acda8(W36HtConn *o) {
    if (o == 0) {
        return TRUE;
    }
    if (o->onEvent == 0) {
        return TRUE;
    }
    o->busy++;
    o->onEvent(o);
    o->busy--;
    if (o->pendingFree != 0 && o->busy == 0) {
        func_020aeda4(o);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
