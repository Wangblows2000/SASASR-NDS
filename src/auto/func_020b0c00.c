/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02112b6c[];
s32 func_0209c578();
extern u8 data_02111b18[];
s32 func_020b1c98();
s32 func_0209bd10();
s32 func_0209c194();
extern u8 data_02111b1c[];
s32 func_0209c69c();

void func_020b0c00(s32 p0) {
    func_0209c578(3, 0, 0x40, data_02112b6c);
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)data_02111b18;
    }
    if (*(u32 *)(v0 + 0xbc) != 0) {
        func_020b1c98(v0, 2);
    }
    s32 t1 = *(u32 *)v0;
    if (t1 != -1) {
        s32 t2 = *(u32 *)(v0 + 0xc4);
        if (t2 != 0) {
            func_0209bd10(t1, t2);
        }
    }
    *(u32 *)v0 = -1;
    *(u32 *)(v0 + 0xac) = 0;
    s32 t3 = *(u32 *)(v0 + 0xc4);
    if (t3 != 0) {
        func_0209c194(t3, 0);
    }
    if (v0 != (s32)data_02111b1c) {
        func_0209c69c(v0);
    }
}

#pragma thumb reset
