#include <nitro/types.h>

#pragma thumb on

extern char data_0210c298[];
extern char data_0210c2a4[];
extern char data_0210c2ac[];
extern char data_0210c2b4[];
extern char data_0210c2bc[];
extern char data_0210c2c4[];
extern char data_0210c2cc[];
extern char data_0210c2d4[];
extern char data_0210c2dc[];
extern char data_0210c2e4[];
extern char data_0210c2ec[];
extern char data_0210c2f4[];
extern char data_0210c2fc[];
extern char data_0210c304[];
extern char data_0210c30c[];
extern char data_0210c314[];
extern char data_0210c32c[];
extern char data_0210c338[];

s32 func_020d683c(char *dst, u32 n, const char *fmt, ...);
u32 func_020e378c(const char *s);
u32 func_020e4a04(const u16 *s);
s32 func_020727a4(void *ctx, const char *key, const void *val, u32 len);
s32 func_0207270c(void *ctx, const char *key, const char *val);

BOOL func_02071e30(void *ctx, char *in, s32 mode) {
    char buf[0x21];

    func_020d683c(buf, 0x21, data_0210c298, 5, 3);
    if (func_020727a4(ctx, data_0210c2a4, buf, func_020e378c(buf))) {
        return FALSE;
    }
    if (func_020727a4(ctx, data_0210c2ac, in, func_020e378c(in))) {
        return FALSE;
    }
    if (func_020727a4(ctx, data_0210c2b4, in + 0xe, func_020e378c(in + 0xe))) {
        return FALSE;
    }
    if (func_020727a4(ctx, data_0210c2bc, in + 0x41, func_020e378c(in + 0x41))) {
        return FALSE;
    }
    if (func_020727a4(ctx, data_0210c2c4, in + 0x6f, func_020e378c(in + 0x6f))) {
        return FALSE;
    }
    if (func_020727a4(ctx, data_0210c2cc, in + 0x15, func_020e378c(in + 0x15))) {
        return FALSE;
    }
    if (func_020727a4(ctx, data_0210c2d4, in + 0x1a, func_020e378c(in + 0x1a))) {
        return FALSE;
    }
    if (func_020727a4(ctx, data_0210c2dc, in + 0x1d, func_020e378c(in + 0x1d))) {
        return FALSE;
    }
    if (func_020727a4(ctx, data_0210c2e4, in + 0x1f, func_020e378c(in + 0x1f))) {
        return FALSE;
    }
    if (func_020727a4(ctx, data_0210c2ec, in + 0x2c, func_020e378c(in + 0x2c))) {
        return FALSE;
    }
    if (func_020727a4(ctx, data_0210c2f4, in + 0x2f, func_020e378c(in + 0x2f))) {
        return FALSE;
    }
    if (func_020727a4(ctx, data_0210c2fc, in + 0x34, func_020e378c(in + 0x34))) {
        return FALSE;
    }
    if (func_020727a4(ctx, data_0210c304, in + 0x7e, func_020e4a04((u16 *)(in + 0x7e)) * 2)) {
        return FALSE;
    }
    if (mode == 1) {
        if (func_020727a4(ctx, data_0210c30c, in + 0x4e, func_020e378c(in + 0x4e))) {
            return FALSE;
        }
    }
    func_020d683c(buf, 0x21, data_0210c314, 5, 3);
    if (func_0207270c(ctx, data_0210c32c, buf)) {
        return FALSE;
    }
    if (func_0207270c(ctx, data_0210c338, in + 0x15)) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
