#include <nitro/types.h>

#pragma thumb on

extern char data_02110348[];
void func_020d680c(char *dst, const char *fmt, ...);
void func_020a57e0(void *p, void *buf, const char *s);

void func_020a57fc(void *p, void *buf, u32 v) {
    char tmp[16];
    func_020d680c(tmp, data_02110348, v);
    func_020a57e0(p, buf, tmp);
}

#pragma thumb reset
