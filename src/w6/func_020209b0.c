#include <nitro/types.h>

#pragma thumb on

extern u8 *data_027e006c;
extern u8 *data_027e0074[];
void func_02029850(u8 *, void *);

void func_020209b0(void *unused, void *arg) {
    s32 n = *(s32 *)(data_027e006c + 0x774);
    s32 i;
    for (i = 0; i < n; i++) {
        u8 *obj = data_027e0074[i];
        if (obj[0xacc] == 0 && *(u32 *)(obj + 0x834) != 0) {
            func_02029850(obj, arg);
        }
    }
}

#pragma thumb reset
