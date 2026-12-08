#include <nitro/types.h>

#pragma thumb on

u8 *func_0206f1cc(s32 mask);
void func_020d5208(const void *src, void *dst, u32 n);
void func_020d5174(void *dst, u8 val, u32 n);
void func_0206efec(const u8 *name, void *b, s32 c);

void func_0206efa4(const u8 *name, void *b, s32 c, s32 unused, const void *key, s32 mode) {
    u8 *p = func_0206f1cc(1);
    func_0206f1cc(0x10);
    if (key != NULL) {
        func_020d5208(key, p + 0x18, 10);
    } else {
        func_020d5174(p + 0x18, 0, 10);
    }
    p[0x22] = mode;
    func_0206efec(name, b, c);
}

#pragma thumb reset
