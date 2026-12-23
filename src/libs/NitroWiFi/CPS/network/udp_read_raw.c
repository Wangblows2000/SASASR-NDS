#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
void OS_SleepThread(void *q);

u8 *udp_read_raw(u32 *out, W41Pcb *c) {
    s32 en = OS_DisableInterrupts();
    u32 n;
    while ((n = c->got) == 0) {
        c->state = 3;
        OS_SleepThread(0);
    }
    OS_RestoreInterrupts(en);
    *out = n;
    return c->buf;
}

#pragma thumb reset
