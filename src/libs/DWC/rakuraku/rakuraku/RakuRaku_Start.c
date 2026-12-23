// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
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
} UnkStruct_0211ecf0;

typedef struct {
    u8 pad0[8];
    u32 x8;
    u32 xc;
    u32 x10;
} UnkStruct_0210d514;

extern UnkStruct_0211ecf0 sRakuRaku;
extern UnkStruct_0210d514 sRakuRakuConfig;
extern u8 sRakuRakuThread[];
typedef struct { u32 w[0xe8 / 4]; } UnkStruct_0211ee5c;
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
    *(volatile u32 *)&sRakuRakuConfig.x10 = a1;
    *(volatile s32 *)&sRakuRaku.x38 = 7;
    sRakuRaku.x7c = a2;
    sRakuRaku.alloc = alloc;
    sRakuRaku.xc = a4;
    sRakuRakuConfig.x8 = stackSize;
    r = RakuRaku_StartWireless(a1);
    sRakuRaku.x74 = 1;
    if (r < 0) {
        sRakuRaku.x78 = r;
        return r;
    }
    sRakuRaku.x30 = sRakuRaku.alloc(sRakuRakuConfig.x8);
    if (sRakuRaku.x30 == NULL) {
        sRakuRaku.x78 = -1;
        return -1;
    }
    if (OS_IsThreadAvailable() != 1) {
        sRakuRaku.x78 = -9;
        return -9;
    }
    OS_CreateThread(sRakuRakuThread, RakuRaku_ThreadMain, NULL,
                  (u8 *)sRakuRaku.x30 + (sRakuRakuConfig.x8 & ~7), sRakuRakuConfig.x8, prio);
    sRakuRaku.x38 = 1;
    sRakuRakuConfig.xc = RakuRaku_GetTimeMs() + 60000;
    sRakuRaku.x10 = 0;
    __clear(&sRakuRakuSettings, sizeof(sRakuRakuSettings));
    RakuRaku_NotifyStatus();
    OS_WakeupThreadDirect(sRakuRakuThread);
    sRakuRaku.x64 = 1;
    return 1;
}

#pragma thumb reset
