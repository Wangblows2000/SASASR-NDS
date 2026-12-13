#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1d58];
    s8 *results;
    s32 *hits;
    s32 count;
} UnkCtx_02073c1c;

typedef struct {
    const char *k[8];
} UnkKeys_02073c1c;

extern const UnkKeys_02073c1c data_0210c570;
extern UnkCtx_02073c1c *data_0211dcf0;
extern char data_0210c5d0[];
extern char data_0210c5d8[];
extern s32 data_0212ce24;
extern char data_0210c5e4[];
extern char data_0210c5f0[];

BOOL func_02072b2c(UnkCtx_02073c1c *ctx, s32 mode);
char *func_02072cf4(UnkCtx_02073c1c *ctx, const char *key);
s32 func_02072d2c(UnkCtx_02073c1c *ctx, const char *key, char *buf, u32 n);
void func_020759e0(void);
s32 func_020e49ac(const char *s);
void func_02075758(s32 kind, s32 code);

BOOL func_02073c1c(void) {
    UnkKeys_02073c1c keys;
    char buf[0x34];
    char num[4];
    BOOL found;
    u32 i;
    UnkCtx_02073c1c *ctx;
    char *s;
    s32 v;
    s32 n;
    s32 j;

    keys = data_0210c570;
    found = FALSE;
    ctx = data_0211dcf0;
    if (!func_02072b2c(ctx, 0)) {
        goto fail;
    }
    if (func_02072cf4(ctx, data_0210c5d0)) {
        func_020759e0();
    }
    s = func_02072cf4(ctx, data_0210c5d8);
    if (s == 0) {
        goto fail;
    }
    v = func_020e49ac(s);
    if (data_0212ce24 == 0x22 || v != 200) {
        goto fail;
    }
    if (func_02072d2c(ctx, data_0210c5e4, num, 4) <= 0) {
        goto fail;
    }
    v = func_020e49ac(num);
    if (data_0212ce24 == 0x22) {
        goto fail;
    }
    if (v == 1 || (v >= 100 && v != 100)) {
        func_02075758(0x11, -0x80e8 - v);
        return FALSE;
    }
    for (i = 0; i < 7; i++) {
        if (keys.k[i] != 0) {
            n = func_02072d2c(ctx, keys.k[i], buf, 0x33);
            if (n < 0) {
                goto fail;
            }
            if (n != 0) {
                found = TRUE;
                if (n < data_0211dcf0->count) {
                    goto fail;
                }
                for (j = 0; j < data_0211dcf0->count; j++) {
                    if (buf[j] == '1') {
                        data_0211dcf0->results[j] |= (s8)(1 << i);
                    }
                }
            }
        }
    }
    n = func_02072d2c(ctx, data_0210c5f0, buf, 0x33);
    if (n < 0) {
        goto fail;
    }
    if (n == 0) {
        goto fail;
    }
    if (n < data_0211dcf0->count) {
        goto fail;
    }
    *data_0211dcf0->hits = 0;
    for (j = 0; j < data_0211dcf0->count; j++) {
        if (buf[j] == '1') {
            (*data_0211dcf0->hits)++;
            if (found) {
                data_0211dcf0->results[j] |= ~0x7f;
            } else {
                data_0211dcf0->results[j] = 1;
            }
        }
    }
    return TRUE;
fail:
    func_02075758(0x11, -0x80fc);
    return FALSE;
}

#pragma thumb reset
