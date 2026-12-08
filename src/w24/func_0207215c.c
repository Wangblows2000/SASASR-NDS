#include <nitro/types.h>

#pragma thumb on

extern char data_0210c378[];
extern char data_0210c384[];
extern char data_0210c38c[];
extern char data_0210c394[];
extern char data_0210c398[];
BOOL func_0207270c(u8 *o, const char *key, const char *val);
char *func_020e3a28(const char *s, const char *sub);
s32 func_020e378c(const char *s);
s32 func_020d683c(char *buf, u32 n, const char *fmt, ...);

BOOL func_0207215c(u8 *o) {
    char buf[8];
    s32 v;
    if (func_0207270c(o, data_0210c378, data_0210c384)) {
        return TRUE;
    }
    v = func_020e378c(func_020e3a28(*(char **)(o + 0x1a34), data_0210c38c) + 4);
    if (v != 0) {
        func_020d683c(buf, 7, data_0210c394, v);
        if (func_0207270c(o, data_0210c398, buf)) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
