#include <nitro/types.h>

#pragma thumb on

extern char data_02112b80[];
s32 OS_SPrintf(char *dst, const char *fmt, ...);
BOOL qr2_buffer_addA(void *b, const char *s);

void qr2_buffer_add_int(void *b, s32 v) {
    char tmp[0x14];
    OS_SPrintf(tmp, data_02112b80, v);
    qr2_buffer_addA(b, tmp);
}

#pragma thumb reset
