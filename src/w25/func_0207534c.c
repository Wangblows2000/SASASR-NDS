#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x24];
    u32 f24;
} UnkStruct_0207534c;

s32 func_02074d9c(void *p);
u64 func_02074d50(void *p);
u32 func_02074fb4(u64 v, u32 key);
s32 func_02074d60(void *p);

s32 func_0207534c(UnkStruct_0207534c *c, void *p) {
    switch (func_02074d9c(p)) {
    case 2:
        return func_02074fb4(func_02074d50(p), c->f24);
    case 3:
        return func_02074d60(p);
    case 1:
        return -1;
    }
    return 0;
}

#pragma thumb reset
