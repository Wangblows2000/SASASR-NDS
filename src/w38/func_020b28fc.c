#include <nitro/types.h>

#pragma thumb on

extern char data_02113608[];
extern u16 data_02102e5c[];
s32 func_020e3870(const char *a, const char *b);
s32 func_020b2dd8(void *c);
char *func_020b28c4(void *c, const char *key, char *def);
s32 func_020e49ac(const char *s);

s32 func_020b28fc(void *c, const char *key, s32 def) {
    char *s;
    const char *p;
    s32 d;
    if (c == 0) {
        return def;
    }
    if (func_020e3870(key, data_02113608) == 0) {
        return func_020b2dd8(c);
    }
    s = func_020b28c4(c, key, 0);
    if (s == 0) {
        return def;
    }
    p = (s[0] != '-') ? s : s + 1;
    d = ((u8)*p >= 0x80) ? 0 : (data_02102e5c[(u8)*p] & 8);
    if (d == 0) {
        return def;
    }
    return func_020e49ac(s);
}

#pragma thumb reset
