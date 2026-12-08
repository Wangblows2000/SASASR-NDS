#include <nitro/types.h>
#include <w41/dns.h>

#pragma thumb on

s32 func_020d83fc(void);
void func_020d8410(s32 e);
u64 func_020d7dd8(void);

void func_020bc94c(W41DnsQuery *q, u32 ip, u16 port) {
    s32 en = func_020d83fc();
    u32 now = (u32)(func_020d7dd8() >> 16);
    W41DnsEntry *best;
    s32 i;
    W41DnsEntry *e;
    u32 maxage;
    best = data_02123fbc;
    maxage = 0;
    for (i = 0; i < 4; i++) {
        e = &data_02123fbc[i];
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
    func_020d5208(q->name, best, 0x20);
    func_020d5208(q, best->data, 0x30);
    best->time = now;
    best->valid = 1;
    best->ip = ip;
    best->port = port;
    func_020d8410(en);
}

#pragma thumb reset
