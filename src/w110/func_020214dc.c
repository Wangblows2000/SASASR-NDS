#include <nitro/types.h>
#pragma thumb on
extern u8 *data_027e006c;
extern u8 *data_027e0074[];
u8 *func_020214dc(void *unused, s32 id) {
    s32 i = 0;
    s32 n = *(s32 *)(data_027e006c + 0x774);
    u8 *obj;
    while (i < n) {
        obj = data_027e0074[i];
        if (id == *(s32 *)(obj + 0xb58)) {
            return obj;
        }
        i++;
    }
    return NULL;
}
#pragma thumb reset
