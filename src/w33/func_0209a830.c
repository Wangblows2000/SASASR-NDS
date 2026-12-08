#include <nitro/types.h>

#pragma thumb on

void *func_02091a04(u8 aid);
BOOL func_02099fa4(void);
s32 func_020ad644(void *p, const void *buf, s32 size, s32 flag);
BOOL func_0209a034(u32 a, const void *src, s32 size);
void func_02075758(s32 kind, s32 code);

void func_0209a830(u8 aid, const void *buf, s32 size, s32 flag) {
    void *p = func_02091a04(aid);
    if (flag) {
        if (!func_02099fa4() || func_020ad644(p, buf, size, flag)) {
            if (!func_0209a034((u32)p, buf, size)) {
                func_02075758(6, -0x17d5e);
            }
        }
    } else {
        func_020ad644(p, buf, size, flag);
    }
}

#pragma thumb reset
