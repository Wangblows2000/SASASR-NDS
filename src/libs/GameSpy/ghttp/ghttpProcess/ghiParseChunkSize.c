#include <nitro/types.h>

#pragma thumb on

extern char data_0210fe4c[];
int STD_TSScanf(void *p, const char *key, int *out);

int ghiParseChunkSize(u8 *p) {
    int v;
    if (STD_TSScanf(p + 0x138, data_0210fe4c, &v) != 1)
        return -1;
    return v;
}

#pragma thumb reset
