#include <nitro/types.h>

#pragma thumb on

typedef void (*UnkFn_02097090)(s32, s32, s32, s32, s32, u32);

u8 *func_020996c0(void);
void func_02096f88(void);
void func_02094580(s32);
s32 func_0208fd44(u32);
void func_020996f4(u32);
void func_020996cc(u32);
s32 func_0209492c(u32);
BOOL func_02097da8(s32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

void func_02097090(s32 a0) {
    s32 flag;
    if (a0 == 0) {
        func_02096f88();
        return;
    }
    func_02094580(a0);
    if (F8(0x15) == 2 || F8(0x15) == 3) {
        flag = F32(0x680) == 0;
        ((UnkFn_02097090)F32(0x770))(0, 1, flag, 0, func_0208fd44(F32(0x680)), F32(0x774));
        return;
    }
    if (F8(0x15) == 0) {
        if (F8(0xd) != 0) {
            flag = F32(0x680) == 0;
            ((UnkFn_02097090)F32(0x770))(0, 1, flag, 0, func_0208fd44(F32(0x680)), F32(0x774));
        }
        if (a0 == 1) {
            func_020996f4(0);
            func_020996cc(0x16);
            if (func_02097da8(func_0209492c(F32(0x678)))) {
                return;
            }
        }
    } else if (F8(0x15) == 1) {
        if (F8(0xd) != 0) {
            flag = F32(0x680) == 0;
            ((UnkFn_02097090)F32(0x770))(0, 1, flag, 0, func_0208fd44(F32(0x680)), F32(0x774));
        }
        if (a0 == 1) {
            func_020996f4(0);
            F32(0x798) = 0;
            func_020996cc(0x16);
            if (func_02097da8(func_0209492c(F32(0x678)))) {
                return;
            }
        }
    }
}

#pragma thumb reset
