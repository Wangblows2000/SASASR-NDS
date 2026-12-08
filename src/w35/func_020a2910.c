#include <nitro/types.h>

#pragma thumb on

extern char data_0210fe4c[];
int func_020dae88(void *p, const char *key, int *out);

int func_020a2910(u8 *p) {
    int v;
    if (func_020dae88(p + 0x138, data_0210fe4c, &v) != 1)
        return -1;
    return v;
}

#pragma thumb reset
