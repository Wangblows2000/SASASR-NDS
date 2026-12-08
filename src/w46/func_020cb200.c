#include <nitro/types.h>

#pragma thumb on

static inline BOOL isLead_020cb200(u32 c) {
    return ((u32)((c ^ 0x20) - 0xa1) < 0x3c) ? TRUE : FALSE;
}

int func_020cb200(const char *s, int i) {
    char c;
    while ((c = s[i]) != 0 && (u8)c != '/' && (u8)c != '\\') {
        i = i + 1 + isLead_020cb200(c & 0xff);
    }
    return i;
}

#pragma thumb reset
