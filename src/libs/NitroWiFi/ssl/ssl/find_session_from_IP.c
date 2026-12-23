#include <nitro/types.h>
#include <w41/dns.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
u64 OS_GetTick(void);

void find_session_from_IP(W41DnsQuery *q, u32 ip, u16 port) {
    s32 en = OS_DisableInterrupts();
    s32 i;
    W41DnsEntry *e;
    q->found = 0;
    for (i = 0; i < 4; i++) {
        e = &session[i];
        if (e->valid != 0 && e->ip == ip && e->port == port) {
            MI_CpuCopy8(e, q->name, 0x20);
            MI_CpuCopy8(e->data, q, 0x30);
            e->time = (u32)(OS_GetTick() >> 16);
            q->found = 1;
            break;
        }
    }
    OS_RestoreInterrupts(en);
}

#pragma thumb reset
