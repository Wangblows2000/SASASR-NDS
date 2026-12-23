#include <nitro/types.h>
#include <w41/dns.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
s32 memcmp(const char *a, const char *b, u32 n);

void find_session_from_id(W41DnsQuery *q) {
    s32 en = OS_DisableInterrupts();
    s32 i;
    W41DnsEntry *e;
    q->found = 0;
    for (i = 0; i < 4; i++) {
        e = &session[i];
        if (e->valid != 0 && e->ip == 0 && e->port == 0 && memcmp(e->name, q->name, 0x20) == 0) {
            MI_CpuCopy8(e->data, q, 0x30);
            q->found = 1;
            break;
        }
    }
    OS_RestoreInterrupts(en);
}

#pragma thumb reset
