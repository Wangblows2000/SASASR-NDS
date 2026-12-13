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

extern UnkSndWork_020c9494 data_02128940;
extern u32 data_02128f80;

s32 func_020d849c(void);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020c9704(void);
void func_020c97e4(void *arg);
void func_020d6b04(void *thread, void (*func)(void *), void *arg, void *stack, u32 stackSize, u32 prio);
void func_020d6da8(void *thread);
void func_020c971c(void);
void func_020ca444(void);
void func_020c9574(s32 a);
void func_020ca4ac(void);

#pragma thumb on
void func_020c9494(void)
{
    UnkSndWork_020c9494 *w = &data_02128940;

    if (w->initialized) {
        return;
    }
    w->initialized = 1;
    if (func_020d849c() == 1) {
        func_020d5208((void *)0x02fffe00, (void *)0x02fffa80, 0x160);
    }
    w->f4fc = 0;
    w->f500 = 0;
    w->f504 = 0;
    w->f508 = -1;
    w->f50c = 0;
    w->f10 = 0x2400;
    w->stackSize = sizeof(w->stack);
    data_02128f80 = 0;
    w->prio = 4;
    func_020c9704();
    w->f4ec = 0;
    w->f4f0 = 0;
    w->f4f8 = 0;
    w->f4f4 = 0;
    func_020d6b04(w->thread, func_020c97e4, NULL, w->stack + sizeof(w->stack), sizeof(w->stack), w->prio);
    func_020d6da8(w->thread);
    func_020c971c();
    func_020ca444();
    if (func_020d849c() == 1) {
        func_020c9574(1);
    }
    func_020ca4ac();
}
#pragma thumb reset
