#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0xc];
    u8 *cur;
} UnkStruct_0211bf5c;

extern UnkStruct_0211bf5c data_0211bf5c;
u32 func_0206f250(void);

u8 func_0206ef0c(void) {
    u8 r = 0xff;
    u32 st = func_0206f250();
    if (st >= 10 && st <= 0x10) {
        r = data_0211bf5c.cur[0x17];
    }
    return r;
}

#pragma thumb reset
