#include <nitro/types.h>
#pragma thumb on
extern u8 *data_027e006c;
extern u8 *data_027e0074[];
void func_020208e0(u8 *, s32, s32, s32);
void func_02023a38(void) {
    s32 i;
    for (i = 0; i < *(s32 *)(data_027e006c + 0x774); i++) {
        u8 *e = data_027e0074[i];
        func_020208e0(e + 0x7b4, 10, *(s32 *)(e + 0xb58), 1);
    }
}
#pragma thumb reset
