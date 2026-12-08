#include <nitro/types.h>

#pragma thumb on

extern char data_0210ec80[];
extern char data_0210ec90[];
extern char data_0210ec3c[];
extern char data_0210ec44[];
extern char data_0210eca8[];
extern char data_0210ed10[];
extern char data_0210ed1c[];
extern char data_0210ed04[];

s32 func_020d683c(char *dst, u32 size, const char *fmt, ...);
s32 func_020e378c(const char *s);

s32 func_02094b90(char *buf, const char *a, const char *b, const char *c, u8 type) {
    char tmp[0x100];
    if (type == 3) {
        func_020d683c(tmp, 0x100, data_0210ec90, data_0210ec80, 0, data_0210ec80, 2);
    } else {
        func_020d683c(tmp, 0x100, data_0210ec3c, data_0210ec80, type);
    }
    func_020d683c(buf, 0x100, data_0210eca8, data_0210ed04, 0x5a, data_0210ec44, a, b, b,
                  data_0210ed10, c, data_0210ed1c, 0, tmp);
    return func_020e378c(buf);
}

#pragma thumb reset
