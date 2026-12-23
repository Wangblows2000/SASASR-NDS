#include <nitro/types.h>

#pragma thumb on

extern char data_021136a4[];

u32 strlen(const char *s);
void memcpy(void *d, const void *s, u32 n);

void BufferAddNTS(char **dst, const char *s, u32 *cnt) {
    u32 n;
    if (s == 0) {
        s = data_021136a4;
    }
    n = strlen(s) + 1;
    memcpy(*dst, s, n);
    *cnt += n;
    *dst += n;
}

#pragma thumb reset
