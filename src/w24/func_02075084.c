#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u8 f4[0xc];
    u8 f10[0xc];
    u32 f1c;
    u32 f20;
    u32 f24;
    u8 pad28[0x14];
    u32 f3c;
} UnkStruct_02075084;

void func_020d5174(void *p, u32 v, u32 n);
void func_020750dc(void *p);
void func_02074e58(void *p, u32 v);
void func_020d0bb4(void *table, u32 poly);
u32 func_020d0c3c(void *table, const void *data, u32 len);

void func_02075084(UnkStruct_02075084 *c, u32 x) {
    u8 table[0x400];
    func_020d5174(c, 0, sizeof(*c));
    c->f0 = sizeof(*c);
    c->f1c = 0;
    c->f24 = x;
    func_020750dc(c->f4);
    func_02074e58(c->f10, 0);
    func_020d0bb4(table, 0xedb88320);
    c->f3c = func_020d0c3c(table, c, 0x3c);
    c->f20 |= 1;
}

#pragma thumb reset
