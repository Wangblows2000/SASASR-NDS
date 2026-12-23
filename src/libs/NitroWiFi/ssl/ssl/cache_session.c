#include <nitro/types.h>
#include <w41/dns.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
u64 OS_GetTick(void);

void cache_session(W41DnsQuery *q, u32 ip, u16 port) {
    s32 en = OS_DisableInterrupts();
    u32 now = (u32)(OS_GetTick() >> 16);
    W41DnsEntry *best;
    s32 i;
    W41DnsEntry *e;
    u32 maxage;
    best = session;
    maxage = 0;
    for (i = 0; i < 4; i++) {
        e = &session[i];
        if (e->valid != 0 && ip != 0 && ip == e->ip && port != 0 && port == e->port) {
            best = e;
            break;
        }
        if (maxage != (u32)-1) {
            if (e->valid == 0) {
                maxage = (u32)-1;
                best = e;
            } else if (now - e->time > maxage) {
                maxage = now - e->time;
                best = e;
            }
        }
    }
    MI_CpuCopy8(q->name, best, 0x20);
    MI_CpuCopy8(q, best->data, 0x30);
    best->time = now;
    best->valid = 1;
    best->ip = ip;
    best->port = port;
    OS_RestoreInterrupts(en);
}

#pragma thumb reset
