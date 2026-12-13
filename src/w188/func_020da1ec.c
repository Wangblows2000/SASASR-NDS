#include <nitro/types.h>
#include <w188/tp.h>

#pragma thumb on
void func_020da1ec(void) {
    while (*(volatile u16 *)&data_0212b6a4.busy != 0) {
    }
}
#pragma thumb reset
