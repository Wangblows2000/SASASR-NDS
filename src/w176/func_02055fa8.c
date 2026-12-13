#include <nitro/types.h>

#pragma thumb on

extern char data_02118acc[];

char *func_02055fa8(const u16 *s) {
    char *d = data_02118acc;
    do {
        *d = *s++;
    } while (*d++ != 0);
    return data_02118acc;
}

#pragma thumb reset
