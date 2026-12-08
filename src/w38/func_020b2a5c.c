#include <nitro/types.h>

#pragma thumb on

extern char data_02113610[];
char *func_020b2a1c(char *s, s32 delim);
BOOL func_020b29e4(const char *s);
BOOL func_020b1eb8(const char *s);
void func_020b2864(void *c, const char *key, const char *val);

void func_020b2a5c(void *c, char *s) {
    char *k;
    char *v;
    for (k = func_020b2a1c(s + 1, '\\'); k != 0; k = func_020b2a1c(0, '\\')) {
        v = func_020b2a1c(0, '\\');
        if (v == 0) {
            v = data_02113610;
        }
        if (func_020b29e4(k) && !func_020b1eb8(k)) {
            func_020b2864(c, k, v);
        }
    }
}

#pragma thumb reset
