#include <nitro/types.h>
#include <w188/tp.h>

#pragma thumb on
void func_020da1dc(u32 mask) {
    while (*(volatile u16 *)&data_0212b6a4.busy & mask) {
    }
}
#pragma thumb reset
