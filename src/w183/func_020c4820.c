#include <nitro/types.h>
extern void *data_020fe318[][4];
#pragma thumb on
void *func_020c4820(u8 *p) {
    return data_020fe318[p[1]][p[0]];
}
#pragma thumb reset
