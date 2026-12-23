#include <nitro/types.h>

typedef struct {
    u32 _0;
    u32 r0;           /* 0x04 */
    u8 _8[0x3c - 0x8];
    void *lr;         /* 0x3c */
    u8 _40[0x64 - 0x40];
    u32 state;        /* 0x64 */
    u32 _68;
    u32 id;           /* 0x6c */
    u32 prio;         /* 0x70 */
    u32 profiler;     /* 0x74 */
    u32 _78;
    u32 _7c;
    u32 _80;
    u32 _84;
    u32 _88;
    u32 _8c;
    u32 stackLo;      /* 0x90 */
    u32 stackHi;      /* 0x94 */
    u32 _98;
    u32 _9c;
    u32 _a0;
    u32 _a4[3];
    u32 _b0;
} UnkStruct_020d6b04;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
u32 OSi_GetUnusedThreadId(void);
void OSi_InsertThreadToList(UnkStruct_020d6b04 *t);
void OS_InitContext(UnkStruct_020d6b04 *t, void (*func)(void *), u32 sp);
void MIi_CpuClear32(u32 data, void *dst, u32 size);
void OS_SetThreadDestructor(UnkStruct_020d6b04 *t, u32 x);
void OS_ExitThread(void);

#pragma thumb on
void OS_CreateThread(UnkStruct_020d6b04 *t, void (*func)(void *), u32 arg, u32 stack, u32 stackSize, u32 prio) {
    u32 e;
    u32 lo;
    u32 id;

    e = OS_DisableInterrupts();
    id = OSi_GetUnusedThreadId();
    t->prio = prio;
    t->id = id;
    t->state = 0;
    t->profiler = 0;
    OSi_InsertThreadToList(t);
    t->stackHi = stack;
    lo = stack - stackSize;
    t->stackLo = lo;
    t->_98 = 0;
    *(u32 *)(stack - 8) = 0xfddb597d;
    *(u32 *)t->stackLo = 0x7bf9dd5b;
    t->_a0 = 0;
    t->_9c = 0;
    OS_InitContext(t, func, stack - 8);
    t->r0 = arg;
    t->lr = (void *)OS_ExitThread;
    MIi_CpuClear32(0, (void *)(lo + 4), stackSize - 12);
    t->_84 = 0;
    t->_88 = 0;
    t->_8c = 0;
    OS_SetThreadDestructor(t, 0);
    t->_80 = 0;
    t->_78 = 0;
    t->_7c = 0;
    MIi_CpuClear32(0, t->_a4, 0xc);
    t->_b0 = 0;
    OS_RestoreInterrupts(e);
}
#pragma thumb reset
