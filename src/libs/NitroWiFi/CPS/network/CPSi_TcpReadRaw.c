#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
void OS_SleepThread(void *q);
void OS_YieldThread(void);
void tck_send_ack(W41Pcb *c, s32 mode);

u8 *CPSi_TcpReadRaw(u32 *out, W41Pcb *c) {
    s32 en;
    if (c->type == 4) tck_send_ack(c, 1);
    if (c->got == 0 && c->type == 4) {
        en = OS_DisableInterrupts();
        while (c->got == 0 && c->type == 4) {
            c->state = 2;
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(en);
    } else {
        OS_YieldThread();
    }
    if ((*out = c->got) != 0) return c->buf;
    return 0;
}

#pragma thumb reset
