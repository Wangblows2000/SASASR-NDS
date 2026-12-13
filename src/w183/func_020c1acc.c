#include <nitro/types.h>
#pragma thumb on
void func_020c1acc(u16 *p) {
    u16 i;
    for (i = 0; i < 16; i++) p[i] = i;
}
#pragma thumb reset
