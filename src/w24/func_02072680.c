#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char *base;
    char *cur;
    u32 f8;
    u32 size;
} UnkStruct_02072680;

extern char data_0210c3c0[];
extern char data_0210c414[];
s32 func_020e378c(const char *s);
s32 func_020728c8(u8 *o, UnkStruct_02072680 *b, s32 n);
s32 func_020d683c(char *buf, u32 n, const char *fmt, ...);

static inline s32 reserve(u8 *o, UnkStruct_02072680 *b, s32 n) {
    return func_020728c8(o, b, n + 0x400);
}

s32 func_02072680(u8 *o) {
    UnkStruct_02072680 *b = (UnkStruct_02072680 *)(o + 0x1a34);
    const char *fmt = data_0210c3c0;
    s32 len;
    if (*(u32 *)(o + 0x1008) != 0) {
        fmt = data_0210c414;
    }
    len = func_020e378c(*(char **)(o + 0x1124));
    len += func_020e378c(fmt) - 4 + func_020e378c(*(char **)(o + 0x1128));
    if (reserve(o, (UnkStruct_02072680 *)(o + 0x1a34), len) != 1) {
        return 1;
    }
    b->cur += func_020d683c(b->cur, b->size, fmt, *(char **)(o + 0x1128), *(char **)(o + 0x1124));
    return 0;
}

#pragma thumb reset
