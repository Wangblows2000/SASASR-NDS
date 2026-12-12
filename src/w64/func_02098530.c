#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210ec44[];
extern u8 data_0210ed5c[];
u8 *func_020996c0(void);
s32 func_020b3270(u32);
u32 func_020b3264(u32, s32);
u32 func_020b28fc(u32, void *, s32);
void *func_020999c4(u32);
void func_020b31e4(u32, u32);
u32 func_0208f65c(u32);
void func_020b28a0(u32, void *, u32);
void func_020b327c(u32, u32, void *, u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

BOOL func_02098530(BOOL a0) {
    BOOL changed = FALSE;
    s32 i = 0;
    for (; i < func_020b3270(F32(0x5e0)); i++) {
        u32 h = func_020b3264(F32(0x5e0), i);
        if (F8(0x15) == 0) {
            BOOL removed;
            u32 key = func_020b28fc(h, data_0210ec44, 0);
            removed = FALSE;
            if (func_020999c4(key) != NULL) {
                func_020b31e4(F32(0x5e0), h);
                i--;
                removed = TRUE;
            }
            if (removed) {
                continue;
            }
        }
        if (F32(0x780) != 0) {
            s32 n = ((s32(*)(s32, u32))F32(0x780))(i, F32(0x784));
            if (n > 0) {
                if (n > 0x7fffff) {
                    n = 0x7fffff;
                }
                func_020b28a0(h, data_0210ed5c, func_0208f65c(0x100) | (n << 8));
            } else {
                func_020b31e4(F32(0x5e0), h);
                i--;
                changed = TRUE;
            }
        } else {
            func_020b28a0(h, data_0210ed5c, func_0208f65c(0x80));
        }
    }
    if (a0 && func_020b3270(F32(0x5e0)) != 0) {
        func_020b327c(F32(0x5e0), 0, data_0210ed5c, 0);
    }
    if (changed && func_020b3270(F32(0x5e0)) == 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
