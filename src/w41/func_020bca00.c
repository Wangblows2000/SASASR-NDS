#include <nitro/types.h>
#include <w41/dns.h>

#pragma thumb on

s32 func_020d83fc(void);
void func_020d8410(s32 e);
s32 func_020e1324(const char *a, const char *b, u32 n);

void func_020bca00(W41DnsQuery *q) {
    s32 en;
    s32 i;
    s32 off;
    W41DnsEntry *tab;
    en = func_020d83fc();
    tab = data_02123fbc;
    for (i = 0; i < 4; i++) {
        off = i * sizeof(W41DnsEntry);
        if (((W41DnsEntry *)((u8 *)tab + off))->valid != 0 && func_020e1324(((W41DnsEntry *)((u8 *)tab + off))->name, q->name, 0x20) == 0) {
            ((W41DnsEntry *)((u8 *)tab + off))->valid = 0;
            break;
        }
    }
    func_020d8410(en);
}

#pragma thumb reset
