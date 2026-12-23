#include <nitro/types.h>

#pragma thumb on

extern char data_02110348[];
void OS_SPrintf(char *dst, const char *fmt, ...);
void gpiAppendStringToBuffer(void *p, void *buf, const char *s);

void gpiAppendIntToBuffer(void *p, void *buf, u32 v) {
    char tmp[16];
    OS_SPrintf(tmp, data_02110348, v);
    gpiAppendStringToBuffer(p, buf, tmp);
}

#pragma thumb reset
