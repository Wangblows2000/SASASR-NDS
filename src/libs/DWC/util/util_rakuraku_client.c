#include <nitro/types.h>
#include "libs/DWC/util/util_rakuraku_client.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_thread.h"

#pragma thumb on

void DWCUtilRakuRakuClient_Start(void) {
    s32 t0 = ((s32 (*)())DWCUtilHeap_Alloc)(0xc, -4);
    *(u32 *)sStatus_util_rakuraku_client = t0;
    s32 t1 = RakuRaku_Start(0xf, 0x40, (u32)DWCUtilRakuRakuClient_OnStatus, (u32)DWCUtilRakuRakuClient_Alloc, (u32)DWCUtilRakuRakuClient_Free, 0x800);
    if (t1 != 1) {
        OS_Terminate();
    }
    OS_Sleep(0xa);
}

void DWCUtilRakuRakuClient_Stop(void) {
    s32 t0 = RakuRaku_Stop();
    if (t0 != 1) {
        OS_Terminate();
    }
    DWCUtilHeap_FreeAndClear(sStatus_util_rakuraku_client);
}

s32 DWCUtilRakuRakuClient_GetResult(void) {
    RakuRakuSettings info;
    switch (*(*(s32 * *)sStatus_util_rakuraku_client)) {
    case 0:
    case 1:
    case 3:
    case 5:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 6:
        if (RakuRaku_GetSettings((s32)&info) != 1) {
            OS_Terminate();
        }
        if ((s32)info.securityType >= 0 && (s32)info.securityType <= 3 && (s32)info.keyIndex == 1) {
            return 3;
        }
        return 5;
    case 7:
        return 4;
    }
}

void DWCUtilRakuRakuClient_SaveSettings(void) {
    RakuRakuSettings buf;
    if (RakuRaku_GetSettings((s32)&buf) != 1) {
        OS_Terminate();
    }
    DWCUtilConfig_ImportRakuRaku(&buf);
}

void DWCUtilRakuRakuClient_OnStatus(const UnkStruct_021202b4 *src) {
    *(*(UnkStruct_021202b4 * *)sStatus_util_rakuraku_client) = *src;
}

void DWCUtilRakuRakuClient_Alloc(s32 p0) {
    ((s32 (*)())DWCUtilHeap_Alloc)(p0, 0x20);
}

void DWCUtilRakuRakuClient_Free(void) {
    ((s32 (*)())DWCUtilHeap_Free)();
}

#pragma thumb reset

