#include <nitro/types.h>

extern u32 data_0212c280;

u32 func_020d83fc(void);
void func_020d8410(u32 e);
BOOL func_020dfee4(void);
void func_020d7a70(u32 mask, u32 value);
void func_020d74c0(void);
void func_020d7550(void);
void func_020d7a40(u32 v);
void func_020d7a60(u32 v);
void func_020d7a94(u32 v);
void func_020d7a30(u32 v);
void func_020d7a50(u32 v);
void func_020d7a84(u32 v);

#pragma thumb on
void func_020e00f8(u32 enable) {
    u32 e = func_020d83fc();

    data_0212c280 = enable;
    if (func_020dfee4()) {
        func_020d7a70(0xf000, enable ? 0x1000 : 0x5000);
        if (enable) {
            func_020d74c0();
            func_020d7550();
            func_020d7a40(8);
            func_020d7a60(8);
            func_020d7a94(8);
        } else {
            func_020d7a30(8);
            func_020d7a50(8);
            func_020d7a84(8);
        }
    }
    func_020d8410(e);
}
#pragma thumb reset
