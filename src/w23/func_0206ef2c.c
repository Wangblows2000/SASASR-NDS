#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0xc];
    u8 *cur;
} UnkStruct_0211bf5c;

extern UnkStruct_0211bf5c data_0211bf5c;
u32 func_0206f250(void);
void func_020d5208(const void *src, void *dst, u32 n);

BOOL func_0206ef2c(void *dst) {
    BOOL r = FALSE;
    u32 st = func_0206f250();
    if (st >= 10 && st <= 0x10) {
        u8 *p = data_0211bf5c.cur;
        if (p[0x17] == 4 || p[0x17] == 8) {
            func_020d5208(p + 0x18, dst, 10);
            r = TRUE;
        }
    }
    return r;
}

#pragma thumb reset
