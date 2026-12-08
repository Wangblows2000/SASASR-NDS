#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 a;
    u64 b;
    u32 sel;
} UnkStruct_02074c98;

void func_020d8650(u32 *out);
void func_02074c98(UnkStruct_02074c98 *p);
void func_02074d64(void *p, u64 v);
void func_02074d7c(void *p, u32 v);
void func_02074e58(void *p, u32 v);

void func_020750dc(void *p) {
    UnkStruct_02074c98 mac;
    u32 buf[8];
    u32 i;
    u64 seed;
    func_020d8650(buf);
    for (i = 1; i < 8; i++) {
        buf[i] = buf[i - 1] ^ buf[i];
    }
    seed = buf[7];
    func_02074c98(&mac);
    if (mac.sel) {
        func_02074d64(p, mac.a);
    } else {
        func_02074d64(p, mac.b);
    }
    func_02074d7c(p, (seed * 0x5d588b656c078965ULL + 0x269ec3) >> 32);
    func_02074e58(p, 1);
}

#pragma thumb reset
