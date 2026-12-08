#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

u8 func_0206f318(u8 v);
void *func_020b5bc0(s32 a);
void func_020d74f4(void *p, u32 n);
void func_020709f4(void *src, void *dst);
void func_020d5174(void *dst, u8 val, u32 n);

void func_0206f28c(u8 v) {
    u8 m = data_0211bf5c.cur[0x22];
    void *s;
    s32 i;
    u8 *cur;
    if (m == 0) {
        m = func_0206f318(v);
    }
    data_0211bf5c.cur[0x17] = m;
    s = func_020b5bc0(0);
    if (s != NULL) {
        func_020d74f4(s, 0x20);
        func_020709f4(s, data_0211bf5c.cur + 0x18);
    }
    cur = data_0211bf5c.cur;
    for (i = 0; i < 10; i++) {
        s8 c = ((s8 *)cur)[0x18 + i];
        if (c < 0x20 || c > 0x7e) {
            func_020d5174(cur + 0x18, 0, 10);
            return;
        }
    }
}

#pragma thumb reset
