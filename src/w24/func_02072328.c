#include <nitro/types.h>

#pragma thumb on

extern char data_0210c38c[];
extern char data_0210c3a8[];
extern char data_0210c3bc[];
char *func_020e3a28(const char *s, const char *sub);
s32 func_020e378c(const char *s);
s32 func_020e49ac(const char *s);
void func_020d72bc(void *p);
void func_020d72f8(void *p);

BOOL func_02072328(u8 *o) {
    char **buf = (char **)(o + 0x1a44);
    char *s = buf[0];
    char *q;
    s32 len;
    char *p;
    char c;
    if (func_020e3a28(s, data_0210c38c) == NULL) {
        return FALSE;
    }
    s = func_020e3a28(s, data_0210c38c) + 4;
    func_020d72bc(o + 0x1a54);
    *(s32 *)(o + 0x1a70) = buf[1] - s;
    func_020d72f8(o + 0x1a54);
    p = func_020e3a28(buf[0], data_0210c3a8);
    if (p == NULL) {
        return TRUE;
    }
    len = func_020e378c(data_0210c3a8);
    q = func_020e3a28(p + len, data_0210c3bc);
    c = *q;
    *q = 0;
    func_020d72bc(o + 0x1a54);
    *(s32 *)(o + 0x1a6c) = func_020e49ac(p + len);
    func_020d72f8(o + 0x1a54);
    *q = c;
    return TRUE;
}

#pragma thumb reset
