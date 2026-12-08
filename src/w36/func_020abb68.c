#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 a; u32 b; } Pair_020abb68;

typedef struct {
    u8 pad0[0xc];
    Pair_020abb68 h;
} Req_020abb68;

extern char data_021114e8[];
extern char data_021114a8[];
extern char data_021114d8[];

BOOL func_020abc18(u8 **p, const char *s, s32 n);
s32 func_020e392c(const void *a, const void *b, u32 n);
void func_020abe6c(void *p, int code, const char *msg);
void func_020abe88(void *p, const char *msg);
void func_020a5dac(void *p, u32 a, s32 type);
int func_020a5e08(void *p, Pair_020abb68 h, void *ctx, void *it, s32 type);
void func_020a8c10(u8 **p, Req_020abb68 *r);
void *func_0209c67c(u32 size);

int func_020abb68(u8 **p, Req_020abb68 *r, const char *s) {
    Pair_020abb68 h;
    u32 *x;
    int ret;
    if (func_020abc18(p, s, 1)) {
        return 4;
    }
    if (func_020e392c(s, data_021114e8, 4) != 0) {
        func_020abe6c(p, 1, data_021114a8);
        func_020a5dac(p, 3, 1);
        return 3;
    }
    h = r->h;
    if (h.a != 0) {
        x = func_0209c67c(4);
        if (x == 0) {
            func_020abe88(p, data_021114d8);
            return 1;
        }
        *x = 0;
        ret = func_020a5e08(p, h, x, r, 0);
        if (ret != 0) {
            return ret;
        }
    }
    func_020a8c10(p, r);
    return 0;
}

#pragma thumb reset
