#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x20];
    u32 f20;
    u8 pad24[0x18];
    u32 f3c;
} UnkStruct_020752fc;

void func_020d0bb4(void *table, u32 poly);
u32 func_020d0c3c(void *table, const void *data, u32 len);

void func_020752fc(UnkStruct_020752fc *c) {
    u8 table[0x400];
    c->f20 &= ~1;
    func_020d0bb4(table, 0xedb88320);
    c->f3c = func_020d0c3c(table, c, 0x3c);
}

#pragma thumb reset
