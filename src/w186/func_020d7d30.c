#include <nitro/types.h>

extern u16 data_02129a44;

#pragma thumb on
void func_020d7d30(u32 n) {
    data_02129a44 |= (u16)(1 << n);
}
#pragma thumb reset
