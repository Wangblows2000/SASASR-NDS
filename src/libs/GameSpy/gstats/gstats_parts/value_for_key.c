#include <nitro/types.h>
#include "base.h"

typedef struct Buf_020ac3b4 Buf_020ac3b4;
typedef struct State_020ac3b4 State_020ac3b4;

struct Buf_020ac3b4 {
    char c[0x100];
};

struct State_020ac3b4 {
    u8 pad0[0x20];
    s32 sel;
};

#pragma thumb on

extern const Buf_020ac3b4 data_020fdfe4;
extern State_020ac3b4 sState_gstats;
extern char data_0211166c[];
extern char sValue_gstats[2][0x100];

char *strcat(char *dst, const char *src);
char *strstr(const char *s, const char *sub);
u32 strlen(const char *s);

char *value_for_key(const char *s, const char *key) {
    Buf_020ac3b4 b = data_020fdfe4;
    char *f;
    char *d;
    s32 i;
    sState_gstats.sel ^= 1;
    strcat(b.c, key);
    strcat(b.c, data_0211166c);
    f = strstr(s, b.c);
    if (f == 0) {
        return 0;
    }
    f += strlen(b.c);
    i = sState_gstats.sel;
    d = sValue_gstats[i];
    while (*f != 0 && *f != '\\') {
        *d++ = *f++;
    }
    *d = 0;
    return sValue_gstats[i];
}

#pragma thumb reset
