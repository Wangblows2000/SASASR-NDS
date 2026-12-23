// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "base.h"

typedef struct RakuRakuConfig RakuRakuConfig;
typedef struct UnkStruct_0211ecf0_RakuRaku_Start UnkStruct_0211ecf0_RakuRaku_Start;
typedef struct UnkStruct_0211ee5c UnkStruct_0211ee5c;

struct RakuRakuConfig {
    /* 000 */ u8 *recordArea;  /* 0211f22c = sRakuRakuMessage + 8 */
    /* 004 */ s32 isDebug;  /* 1; guards two MAC to text conversions whose result is not used (tentative) */
    /* 008 */ u32 stackSize;  /* 800 */
    /* 00c */ u32 deadline;  /* 1 = none, else time in ms (RakuRaku_GetTimeMs) */
    /* 010 */ u32 maxAccessPoints;  /* 40 */
};

struct UnkStruct_0211ecf0_RakuRaku_Start {
    u8 pad0[4];
    void *(*alloc)(u32 size);
    u8 pad8[4];
    u32 xc;
    u32 x10;
    u8 pad14[0x30 - 0x14];
    void *x30;
    u8 pad34[4];
    s32 x38;
    u8 pad3c[0x64 - 0x3c];
    s32 x64;
    u8 pad68[0x74 - 0x68];
    s32 x74;
    s32 x78;
    u32 x7c;
};

struct UnkStruct_0211ee5c { u32 w[0xe8 / 4]; };

#pragma thumb on

extern UnkStruct_0211ecf0_RakuRaku_Start sRakuRaku;
extern RakuRakuConfig sRakuRakuConfig;
extern u8 sRakuRakuThread[];
extern UnkStruct_0211ee5c sRakuRakuSettings;

s32 RakuRaku_StartWireless(u32 a);
s32 OS_IsThreadAvailable(void);
void OS_CreateThread(void *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize, u32 prio);
void OS_WakeupThreadDirect(void *thread);
u32 RakuRaku_GetTimeMs(void);
void RakuRaku_NotifyStatus(void);
void RakuRaku_ThreadMain(void *arg);

s32 RakuRaku_Start(u32 prio, u32 a1, u32 a2, void *(*alloc)(u32 size), u32 a4, u32 stackSize) {
    s32 r;

    if (sRakuRaku.x38 >= 1 && sRakuRaku.x38 <= 5) {
        return -10;
    }
    /* Volatile accesses: the target keeps these two stores in source order. */
    *(volatile u32 *)&sRakuRakuConfig.maxAccessPoints = a1;
    *(volatile s32 *)&sRakuRaku.x38 = 7;
    sRakuRaku.x7c = a2;
    sRakuRaku.alloc = alloc;
    sRakuRaku.xc = a4;
    sRakuRakuConfig.stackSize = stackSize;
    r = RakuRaku_StartWireless(a1);
    sRakuRaku.x74 = 1;
    if (r < 0) {
        sRakuRaku.x78 = r;
        return r;
    }
    sRakuRaku.x30 = sRakuRaku.alloc(sRakuRakuConfig.stackSize);
    if (sRakuRaku.x30 == NULL) {
        sRakuRaku.x78 = -1;
        return -1;
    }
    if (OS_IsThreadAvailable() != 1) {
        sRakuRaku.x78 = -9;
        return -9;
    }
    OS_CreateThread(sRakuRakuThread, RakuRaku_ThreadMain, NULL,
                  (u8 *)sRakuRaku.x30 + (sRakuRakuConfig.stackSize & ~7), sRakuRakuConfig.stackSize, prio);
    sRakuRaku.x38 = 1;
    sRakuRakuConfig.deadline = RakuRaku_GetTimeMs() + 60000;
    sRakuRaku.x10 = 0;
    __clear(&sRakuRakuSettings, sizeof(sRakuRakuSettings));
    RakuRaku_NotifyStatus();
    OS_WakeupThreadDirect(sRakuRakuThread);
    sRakuRaku.x64 = 1;
    return 1;
}

#pragma thumb reset
