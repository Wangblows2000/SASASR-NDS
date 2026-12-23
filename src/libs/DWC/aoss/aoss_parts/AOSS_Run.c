// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/aoss/aoss_wlan.h"

typedef struct W60Ctx_02075b64 W60Ctx_02075b64;

struct W60Ctx_02075b64 {
    u8 pad0[0x14];
    void *buf;      /* 0x14 */
};

#pragma thumb on

s32 AOSS_Run(AossRequest *o) {
    s32 err;
    s32 r;

    if (o->joinTries == 0 || o->joinTries < -1 || o->joinWait < -1 || o->replyTries == 0 || o->replyTries < -1 || o->replyWait < -1 ||
        o->replyTimeout < -1 || o->nameLength == 0 || o->nameLength > 0x100 || ((u8 *)&o->name)[o->nameLength - 1] != 0) {
        err = -1;
    } else {
        err = 0;
    }
    if ((*(u32 *)sAossDriver) == 0 || (*(u32 *)data_0211eb4c) == 0) {
        err = -1;
    }
    if (err == -1) {
        o->result = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    (*(W60Ctx_02075b64 *)&sAossState).buf = ((void * (*)(u32))AOSS_Alloc)(0x5f8);
    if ((*(W60Ctx_02075b64 *)&sAossState).buf == NULL) {
        o->result = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    AOSS_SetProgress(-1);
    r = AOSS_RunProtocol(o);
    AOSS_Free((s32)(*(W60Ctx_02075b64 *)&sAossState).buf);
    AOSS_FreeWlanInfo();
    if (sAossConnectionState != -1) {
        ((void (*)(s32))AOSS_CloseSocket)(sAossConnectionState);
    }
    return r;
}

#pragma thumb reset
