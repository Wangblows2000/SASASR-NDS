#include <nitro/types.h>
extern u16 data_02129524;
void func_020cf68c(s32 mask);
#pragma thumb on
void func_020cfc94(s32 mask) {
    data_02129524 |= (u16)mask;
    func_020cf68c(mask);
}
#pragma thumb reset
