#include <nitro/types.h>
#include <w41/dns.h>

#pragma thumb on

s32 func_020d83fc(void);
void func_020d8410(s32 e);
s32 func_020e1324(const char *a, const char *b, u32 n);

void func_020bc860(W41DnsQuery *q) {
    s32 en = func_020d83fc();
    s32 i;
    W41DnsEntry *e;
    q->found = 0;
    for (i = 0; i < 4; i++) {
        e = &data_02123fbc[i];
        if (e->valid != 0 && e->ip == 0 && e->port == 0 && func_020e1324(e->name, q->name, 0x20) == 0) {
            func_020d5208(e->data, q, 0x30);
            q->found = 1;
            break;
        }
    }
    func_020d8410(en);
}

#pragma thumb reset
