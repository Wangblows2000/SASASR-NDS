#include <nitro/types.h>
#include <w24/mod.h>

#pragma thumb on

extern char data_0210c154[];
extern char data_0210c160[];
extern char data_0210c168[];
extern char data_0210c170[];
extern char data_0210c178[];
extern char data_0210c17c[];
extern char data_0210c184[];
extern u8 data_0211bf90[];
extern u32 data_0211dc70;
u32 func_020e378c(const char *s);
u32 func_020e4a04(const u16 *s);
s32 func_020727a4(void *a, const char *key, const void *val, u32 len);
BOOL func_02071c70(u8 *buf, u8 *src);
BOOL func_02071e30(void *a, u8 *buf, u32 v);

s32 func_020718f0(void *a, const char *b, const u16 *c) {
    u8 buf[0x94];

    if (*(u64 *)((u8 *)&data_0211bf84 + 0xc) == 0) {
        if (func_020727a4(a, data_0210c160, data_0210c154, func_020e378c(data_0210c154))) {
            return 8;
        }
    } else {
        if (func_020727a4(a, data_0210c160, data_0210c168, func_020e378c(data_0210c168))) {
            return 8;
        }
        if (func_020727a4(a, data_0210c170, b, func_020e378c(b))) {
            return 8;
        }
    }
    if (!func_02071c70(buf, data_0211bf90)) {
        return 5;
    }
    if (!func_02071e30(a, buf, data_0211dc70)) {
        return 8;
    }
    if (data_0211bf84.f0 == 1) {
        if (func_020727a4(a, data_0210c17c, data_0210c178, func_020e378c(data_0210c178))) {
            return 8;
        }
    }
    if (func_020e4a04(c) != 0) {
        if (func_020727a4(a, data_0210c184, c, func_020e4a04(c) * 2)) {
            return 8;
        }
    }
    return 0;
}

#pragma thumb reset
