#include <nitro/types.h>

#pragma thumb on

char *func_020b28c4(void *c, const char *key, char *def);
double func_020e4444(const char *s);

double func_020b296c(void *c, const char *key, double def) {
    char *s = func_020b28c4(c, key, NULL);
    if (s != NULL) {
        def = func_020e4444(s);
    }
    return def;
}

#pragma thumb reset
