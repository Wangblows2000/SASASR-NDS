#include <nitro/types.h>

#pragma thumb on

extern char data_02111934[];
extern char data_02120e64[];
int func_020d683c(char *, s32, const char *, ...);
s32 func_020aff94(const char *);

s32 func_020affbc(const char *name, s32 arg) {
    char buf[0x40];
    if (name == NULL) {
        name = buf;
        func_020d683c(buf, 0x40, data_02111934, data_02120e64, arg);
    }
    return func_020aff94(name);
}

#pragma thumb reset
