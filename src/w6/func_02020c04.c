#include <nitro/types.h>

#pragma thumb on

extern u8 *data_027e006c;
u8 *func_02031e64(void *);
void func_02030c44(void *, s32);
void func_02007898(void *);
void func_0200da38(void *, s32);

void func_02020c04(void) {
    if (func_02031e64(data_027e006c)[0xacc] != 0) {
        data_027e006c[0x785] = 1;
        func_02030c44(data_027e006c, 3);
        func_02007898(*(void **)(data_027e006c + 0x4c));
        func_0200da38(*(void **)(data_027e006c + 0x58), 1);
    }
}

#pragma thumb reset
