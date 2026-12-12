#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x59c];
    char key[0x100];
    s32 mode;
    s32 ascending;
} UnkCtx_020b32c0;

typedef struct {
    u32 f0;
    UnkCtx_020b32c0 *ctx;
} UnkGlobal_020b32c0;

extern UnkGlobal_020b32c0 data_02121b74;
extern char data_021136a4[];

s32 func_020b28fc(void *c, const char *key, s32 def);
double func_020b296c(void *c, const char *key, double def);
char *func_020b28c4(void *c, const char *key, char *def);
s32 func_020e3870(const char *a, const char *b);
s32 func_020e6b14(const char *a, const char *b);

s32 func_020b32c0(void *a, void *b) {
    UnkCtx_020b32c0 *ctx;
    s32 d;
    double f;
    char *key;

    ctx = data_02121b74.ctx;
    key = ctx->key;
    switch (ctx->mode) {
    case 0:
        d = func_020b28fc(a, key, 0) - func_020b28fc(b, key, 0);
        break;
    case 1:
        f = func_020b296c(a, key, 0.0) - func_020b296c(b, key, 0.0);
        if (data_02121b74.ctx->ascending == 0) {
            f = 0.0 - f;
        }
        if ((float)f > 0.0f) {
            return 1;
        }
        return -((float)f < 0.0f);
    case 2:
        d = func_020e3870(func_020b28c4(a, key, data_021136a4), func_020b28c4(b, key, data_021136a4));
        break;
    case 3:
        d = func_020e6b14(func_020b28c4(a, key, data_021136a4), func_020b28c4(b, key, data_021136a4));
        break;
    default:
        return 0;
    }
    if (data_02121b74.ctx->ascending == 0) {
        d = -d;
    }
    return d;
}

#pragma thumb reset
