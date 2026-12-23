// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/NitroWiFi/WCM/wcm_system.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_alarm.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroWiFi/WCM/wcm_cpsif.h"

typedef struct W39CtxHolder_WCMi_Init W39CtxHolder_WCMi_Init;

struct W39CtxHolder_WCMi_Init {
    u32 f0;
    W39Ctx *ctx;
};

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

int WCMi_Init(W39Ctx *buf, int size, u8 id) {
    int en = OS_DisableInterrupts();
    int need = 0;
    if ((*(W39CtxHolder_WCMi_Init *)wcmw).ctx != 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    if (buf == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    if ((u32)buf & 0x1f) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    MI_CpuFill8(buf, 0, size);
    if (id == 0) {
        id = *(u8 *)&(*(W39CtxHolder_WCMi_Init *)wcmw);
        if (id == 0) {
            id = ((u8 (*)(void))WcmGetDefaultDevice)();
        }
    }
    if (!WcmGetWorkSize((u8 *)&need, id)) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    if (size < need) {
        OS_RestoreInterrupts(en);
        return 6;
    }
    (*(W39CtxHolder_WCMi_Init *)wcmw).ctx = buf;
    (*(W39CtxHolder_WCMi_Init *)wcmw).ctx->state = 1;
    (*(W39CtxHolder_WCMi_Init *)wcmw).ctx->f12da = 0;
    (*(W39CtxHolder_WCMi_Init *)wcmw).ctx->f12d8 = 0;
    (*(W39CtxHolder_WCMi_Init *)wcmw).ctx->f12dc = 0;
    (*(W39CtxHolder_WCMi_Init *)wcmw).ctx->f12dd = 0;
    (*(W39CtxHolder_WCMi_Init *)wcmw).ctx->f12df = id;
    WcmInitOption();
    WCMi_InitCpsif();
    if (!OS_IsTickAvailable()) {
        OS_InitTick();
    }
    if (!OS_IsAlarmAvailable()) {
        OS_InitAlarm();
    }
    OS_CreateAlarm((*(W39CtxHolder_WCMi_Init *)wcmw).ctx->alarm);
    OS_RestoreInterrupts(en);
    return 0;
}

#pragma thumb reset
