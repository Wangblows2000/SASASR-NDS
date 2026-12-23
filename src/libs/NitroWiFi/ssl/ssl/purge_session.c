#include <nitro/types.h>
#include <w41/dns.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);
s32 memcmp(const char *a, const char *b, u32 n);

void purge_session(W41DnsQuery *q) {
    s32 en;
    s32 i;
    s32 off;
    W41DnsEntry *tab;
    en = OS_DisableInterrupts();
    tab = session;
    for (i = 0; i < 4; i++) {
        off = i * sizeof(W41DnsEntry);
        if (((W41DnsEntry *)((u8 *)tab + off))->valid != 0 && memcmp(((W41DnsEntry *)((u8 *)tab + off))->name, q->name, 0x20) == 0) {
            ((W41DnsEntry *)((u8 *)tab + off))->valid = 0;
            break;
        }
    }
    OS_RestoreInterrupts(en);
}

#pragma thumb reset
