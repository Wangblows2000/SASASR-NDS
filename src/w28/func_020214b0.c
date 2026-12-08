#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_027e006c {
    u8 pad[0x5c];
    void *f5c;
} UnkStruct_027e006c;

extern UnkStruct_027e006c *data_027e006c;
BOOL func_02031f90(UnkStruct_027e006c *p);
void func_0200c734(void *p);

void func_020214b0(u8 *p0) {
    if (*(u8 *)(*(u8 **)(p0 + 0x8) + 0xacc) != 0) {
        if (func_02031f90(data_027e006c) == 0) {
            func_0200c734(data_027e006c->f5c);
        }
    }
}

#pragma thumb reset
