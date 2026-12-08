#include <nitro/types.h>
#include <w41/dns.h>

#pragma thumb on

s32 func_020d83fc(void);
void func_020d8410(s32 e);
u64 func_020d7dd8(void);

void func_020bc8d4(W41DnsQuery *q, u32 ip, u16 port) {
    s32 en = func_020d83fc();
    s32 i;
    W41DnsEntry *e;
    q->found = 0;
    for (i = 0; i < 4; i++) {
        e = &data_02123fbc[i];
        if (e->valid != 0 && e->ip == ip && e->port == port) {
            func_020d5208(e, q->name, 0x20);
            func_020d5208(e->data, q, 0x30);
            e->time = (u32)(func_020d7dd8() >> 16);
            q->found = 1;
            break;
        }
    }
    func_020d8410(en);
}

#pragma thumb reset
