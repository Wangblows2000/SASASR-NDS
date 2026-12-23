#include <nitro/types.h>
#include "w36/ht.h"

#pragma thumb on

BOOL gti2SocketErrorCallback(W36HtConn *o) {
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
        gti2CloseSocket(o);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
