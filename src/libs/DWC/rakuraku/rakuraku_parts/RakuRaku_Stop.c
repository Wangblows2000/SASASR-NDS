// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct UnkStruct_0211ecf0_RakuRaku_Stop UnkStruct_0211ecf0_RakuRaku_Stop;

struct UnkStruct_0211ecf0_RakuRaku_Stop {
    u8 pad0[0xc];
    void (*free)(void *p);  /* 0x0c */
    s32 x10;                /* 0x10 */
    u8 pad14[0x30 - 0x14];
    void *x30;              /* 0x30 */
    u8 pad34[4];
    s32 x38;                /* 0x38 */
    u8 pad3c[0x64 - 0x3c];
    s32 x64;                /* 0x64 */
    u8 pad68[0x74 - 0x68];
    s32 x74;                /* 0x74 */
};

#pragma thumb on

s32 RakuRaku_Stop(void) {
    if ((*(UnkStruct_0211ecf0_RakuRaku_Stop *)&sRakuRaku).x64 != 0) {
        s32 old = (*(UnkStruct_0211ecf0_RakuRaku_Stop *)&sRakuRaku).x38;
        (*(UnkStruct_0211ecf0_RakuRaku_Stop *)&sRakuRaku).x10 = 1;
        while ((*(UnkStruct_0211ecf0_RakuRaku_Stop *)&sRakuRaku).x38 >= 1 && (*(UnkStruct_0211ecf0_RakuRaku_Stop *)&sRakuRaku).x38 <= 5) {
            OS_Sleep(100);
        }
        OS_Sleep(500);
        while (!OS_IsThreadTerminated(sRakuRakuThread)) {
            OS_WakeupThreadDirect(sRakuRakuThread);
            OS_JoinThread((OSThread *)sRakuRakuThread);
        }
        if ((*(UnkStruct_0211ecf0_RakuRaku_Stop *)&sRakuRaku).x30 != NULL) {
            (*(UnkStruct_0211ecf0_RakuRaku_Stop *)&sRakuRaku).free((*(UnkStruct_0211ecf0_RakuRaku_Stop *)&sRakuRaku).x30);
            (*(UnkStruct_0211ecf0_RakuRaku_Stop *)&sRakuRaku).x30 = NULL;
        }
        (*(UnkStruct_0211ecf0_RakuRaku_Stop *)&sRakuRaku).x64 = 0;
        if (old != (*(UnkStruct_0211ecf0_RakuRaku_Stop *)&sRakuRaku).x38) {
            RakuRaku_NotifyStatus();
        }
    }
    if ((*(UnkStruct_0211ecf0_RakuRaku_Stop *)&sRakuRaku).x74 > 0) {
        s32 r = RakuRaku_StopWireless();
        (*(UnkStruct_0211ecf0_RakuRaku_Stop *)&sRakuRaku).x74 = 0;
        return r;
    }
    return -10;
}

#pragma thumb reset
