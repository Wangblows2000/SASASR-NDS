#include <nitro/types.h>
#include "libs/DWC/util/util_aoss_client.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/aoss/aoss_wlan.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef struct UnkStruct_02120284_DWCUtilAossClient_Poll UnkStruct_02120284_DWCUtilAossClient_Poll;

struct UnkStruct_02120284_DWCUtilAossClient_Poll {
    u8 f0;
    u8 pad[3];
    u8 *obj;
};

#pragma thumb on

void DWCUtilAossClient_Start(void) {
    UnkBlock_0207ec08 blk;
    sWork_util_aoss_client.obj = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(0x26c, 4);
    sWork_util_aoss_client.f0 = 0;
    MIi_CpuClear16(0, &blk, sizeof(blk));
    blk.type = 0x50;
    blk.len = 0xc;
    MI_CpuCopy8(data_020fd8d4, blk.data, 0xc);
    sWork_util_aoss_client.obj->h0 = 3;
    sWork_util_aoss_client.obj->blk = blk;
    sWork_util_aoss_client.obj->v[0] = 1;
    sWork_util_aoss_client.obj->v[1] = -1;
    sWork_util_aoss_client.obj->v[2] = 1;
    sWork_util_aoss_client.obj->v[3] = -1;
    sWork_util_aoss_client.obj->v[4] = -1;
    OS_GetMacAddress((s32)sWork_util_aoss_client.obj->f110);
    if (((BOOL (*)(void (*)(void), void (*)(void)))AOSS_Init)(((void (*)(void))DWCUtilAossClient_Alloc), DWCUtilAossClient_Free)) {
        OS_Terminate();
    }
}

void DWCUtilAossClient_Finish(s32 p0) {
    AOSS_Shutdown();
    if ((s32)p0 != 0) {
        s32 t0 = *(u32 *)((u8 *)((u8 *)&sWork_util_aoss_client) + 0x4);
        s32 t1 = *(u8 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sWork_util_aoss_client) + 0x4) + 0x116);
        if (t1 == 0) {
            s32 t2 = *(u8 *)((u8 *)&sWork_util_aoss_client);
            if (t2 == 1) {
                ((s32 (*)())DWCUtilConfig_ImportAoss)((t0 + 0x117), t2, t1, t0);
            }
        }
    }
    DWCUtilHeap_FreeAndClear(data_02120288);
}

s32 DWCUtilAossClient_Poll(void) {
    u8 st;
    if (!AOSS_Run((AossRequest *)(*(UnkStruct_02120284_DWCUtilAossClient_Poll *)&sWork_util_aoss_client).obj)) {
        (*(UnkStruct_02120284_DWCUtilAossClient_Poll *)&sWork_util_aoss_client).f0 = 1;
        return 1;
    }
    st = (*(UnkStruct_02120284_DWCUtilAossClient_Poll *)&sWork_util_aoss_client).obj[0x116];
    if (st == 1 || (u8)(st + 253) <= 2) {
        return 0;
    }
    return 2;
}

void DWCUtilAossClient_Alloc(s32 p0) {
    ((s32 (*)())DWCUtilHeap_Alloc)(p0, 0x20);
}

void DWCUtilAossClient_Free(void) {
    ((s32 (*)())DWCUtilHeap_Free)();
}

#pragma thumb reset

