#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f4fc[];

BOOL gsUdpEngineNoApp(void) {
    W34Nn *nn = gsUdpEngineGetEngine();
    if (nn->init == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f4fc);
        return TRUE;
    }
    if (nn->cb14 != 0 || nn->cb20 != 0 || nn->cb10 != 0 || nn->cb24 != 0 || nn->cb18 != 0 || nn->cb1c != 0 || nn->cb28 != 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
