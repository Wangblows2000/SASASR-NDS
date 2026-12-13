#include <nitro/types.h>
#pragma thumb on
int func_020d2b7c(const u16 *s) {
    int n = 0;
    while (*s++ != 0)
        n++;
    return n;
}
#pragma thumb reset
