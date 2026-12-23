#include <nitro/types.h>

#pragma thumb on

extern char data_02113608[];
extern u16 __ctype_mapC[];
s32 strcmp(const char *a, const char *b);
s32 SBServerGetPing(void *c);
char *SBServerGetStringValue(void *c, const char *key, char *def);
s32 atoi(const char *s);

s32 SBServerGetIntValue(void *c, const char *key, s32 def) {
    char *s;
    const char *p;
    s32 d;
    if (c == 0) {
        return def;
    }
    if (strcmp(key, data_02113608) == 0) {
        return SBServerGetPing(c);
    }
    s = SBServerGetStringValue(c, key, 0);
    if (s == 0) {
        return def;
    }
    p = (s[0] != '-') ? s : s + 1;
    d = ((u8)*p >= 0x80) ? 0 : (__ctype_mapC[(u8)*p] & 8);
    if (d == 0) {
        return def;
    }
    return atoi(s);
}

#pragma thumb reset
