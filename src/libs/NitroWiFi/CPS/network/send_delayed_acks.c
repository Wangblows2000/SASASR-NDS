#include <nitro/types.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[8]; W41Sock *list; } UnkStruct_02129724;
extern UnkStruct_02129724 OSi_ThreadInfo;
extern u8 sDelayedAckAlarm_network[];
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
u32 OS_GetTick(void);
void tck_send_ack(W41Pcb *c, s32 mode);
void OS_CancelAlarm(void *alarm);
void OS_SetAlarm(void *alarm, u64 tick, void (*h)(void *), void *arg);
void delayed_ack_alarm(void *arg);

void send_delayed_acks(void) {
    u32 min = (u32)-1;
    s32 en = OS_DisableInterrupts();
    u32 now = OS_GetTick();
    W41Sock *s;
    W41Pcb *c;
    u32 el;
    for (s = OSi_ThreadInfo.list; s != 0; s = s->next) {
        c = s->pcb;
        if (c != 0 && c->owner != 0 && c->type == 4 && c->retry != 0) {
            el = now - c->time;
            if (el >= 0x1991b) {
                tck_send_ack(c, 1);
            } else if ((u64)0x1991b - el < min) {
                min = 0x1991b - el;
            }
        }
    }
    if (min != (u32)-1) {
        OS_CancelAlarm(sDelayedAckAlarm_network);
        OS_SetAlarm(sDelayedAckAlarm_network, min, delayed_ack_alarm, 0);
    }
    OS_RestoreInterrupts(en);
}

#pragma thumb reset
