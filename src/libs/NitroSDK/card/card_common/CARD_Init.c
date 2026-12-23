#include <nitro/types.h>

typedef struct {
    u32 f0;
    s32 initialized;
    u32 prio;
    u32 stackSize;
    u32 f10;
    u8 pad14[0x14];
    u8 thread[0xc0];
    u8 stack[0x400];
    u32 f4e8;
    u32 f4ec;
    u32 f4f0;
    u32 f4f4;
    u32 f4f8;
    u32 f4fc;
    u32 f500;
    u32 f504;
    s32 f508;
    u32 f50c;
} UnkSndWork_020c9494;

extern UnkSndWork_020c9494 cardi_common;
extern u32 sRomStat_card_rom;

s32 OS_GetBootType(void);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void CARDi_InitResourceLock(void);
void CARDi_TaskThread(void *arg);
void OS_CreateThread(void *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize, u32 prio);
void OS_WakeupThreadDirect(void *thread);
void CARDi_InitCommand(void);
void CARDi_InitRom(void);
void CARD_Enable(s32 a);
void CARD_InitPulledOutCallback(void);

#pragma thumb on
void CARD_Init(void)
{
    UnkSndWork_020c9494 *w = &cardi_common;

    if (w->initialized) {
        return;
    }
    w->initialized = 1;
    if (OS_GetBootType() == 1) {
        MI_CpuCopy8((void *)0x02fffe00, (void *)0x02fffa80, 0x160);
    }
    w->f4fc = 0;
    w->f500 = 0;
    w->f504 = 0;
    w->f508 = -1;
    w->f50c = 0;
    w->f10 = 0x2400;
    w->stackSize = sizeof(w->stack);
    sRomStat_card_rom = 0;
    w->prio = 4;
    CARDi_InitResourceLock();
    w->f4ec = 0;
    w->f4f0 = 0;
    w->f4f8 = 0;
    w->f4f4 = 0;
    OS_CreateThread(w->thread, CARDi_TaskThread, NULL, w->stack + sizeof(w->stack), sizeof(w->stack), w->prio);
    OS_WakeupThreadDirect(w->thread);
    CARDi_InitCommand();
    CARDi_InitRom();
    if (OS_GetBootType() == 1) {
        CARD_Enable(1);
    }
    CARD_InitPulledOutCallback();
}
#pragma thumb reset
