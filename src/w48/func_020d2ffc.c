#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

s32 func_020d83fc(void);
void func_020d8410(s32 e);

void func_020d2ffc(u32 id, const u8 *src, u32 len) {
    u8 *p = data_0212954c.list;
    s32 e;
    u32 i;
    if (p == NULL) {
        return;
    }
    while (*(u32 *)(p + 0x4b8) != id) {
        if (p == NULL) {
            return;
        }
        p = *(u8 **)(p + 0x4bc);
    }
    e = func_020d83fc();
    for (i = 0; i < len; i++) {
        p[0x4a8 + i] = src[i];
    }
    func_020d8410(e);
}

#pragma thumb reset
