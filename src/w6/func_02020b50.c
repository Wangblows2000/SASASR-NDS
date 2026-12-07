#include <nitro/types.h>

#pragma thumb on

extern u8 *data_027e006c;
extern u8 *data_027e0074[];
void func_0202b428(u8 *, s32, s32);

void func_02020b50(void) {
    s32 i;
    for (i = 0; i < *(s32 *)(data_027e006c + 0x774); i++) {
        u8 *obj = data_027e0074[i];
        if (obj[0xacc] == 0) {
            func_0202b428(obj, 0, 0);
            obj[0xace] = 1;
        }
    }
}

#pragma thumb reset
