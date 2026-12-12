#include <nitro/types.h>
#include "w63/hctx.h"

#pragma thumb on

extern char data_0210ea94[];
extern char data_0210eabc[];
extern char data_0210eae0[];
extern char *data_0210e9e0;

char *func_020e3818(char *dst, const char *src, u32 n);
u32 func_020e4670(const char *s, char **end, s32 base);
void func_0208e484(u8 *p, char *s, u32 a, u32 b, u32 c, u32 d);
void func_0208ebe0(u32 v);

void func_0208e858(s32 mode, u8 *cfg) {
    char name[21];
    char tmp[9] = {0};
    u32 a;
    u32 b;
    u32 c;
    u32 d;

    data_0210e9e4.unk8 = -1;
    data_0210e9e4.unk54 = 0;
    data_0210e9e4.unk58 = 0;
    data_0210e9e4.unk5c = 0;
    data_0210e9e4.unk60 = 0;
    data_0210e9e4.unk64 = 0;
    switch (mode) {
    case 0:
        data_0210e9e0 = data_0210ea94;
        break;
    case 1:
        data_0210e9e0 = data_0210eabc;
        break;
    case 2:
        data_0210e9e0 = data_0210eae0;
        break;
    }
    func_020e3818(name, (char *)cfg, 0x14);
    name[20] = 0;
    a = func_020e4670(func_020e3818(tmp, (char *)cfg + 0x14, 8), 0, 0x10);
    b = func_020e4670(func_020e3818(tmp, (char *)cfg + 0x1c, 8), 0, 0x10);
    c = func_020e4670(func_020e3818(tmp, (char *)cfg + 0x24, 8), 0, 0x10);
    d = func_020e4670(func_020e3818(tmp, (char *)cfg + 0x2c, 8), 0, 0x10);
    func_0208e484(cfg + 0x34, name, a, b, c, d);
    func_0208ebe0(0);
    data_0210e9e4.state = 3;
    data_0210e9e4.unk4 = 1;
}

#pragma thumb reset
