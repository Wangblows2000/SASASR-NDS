#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 a; u32 b; } Pair_020a9d34;

typedef struct {
    u8 pad0[0xc];
    Pair_020a9d34 h;
} Req_020a9d34;

typedef struct {
    u32 a;
    u32 b;
} Ctx_020a9d34;

extern char data_02111094[];
extern char data_02111048[];
extern char data_02111084[];

BOOL func_020abc18(u8 **p, const char *s, s32 n);
s32 func_020e392c(const void *a, const void *b, u32 n);
void func_020abe6c(void *p, int code, const char *msg);
void func_020abe88(void *p, const char *msg);
void func_020a5dac(void *p, u32 a, s32 type);
int func_020a5e08(void *p, Pair_020a9d34 h, void *ctx, void *it, s32 type);
void func_020a8c10(u8 **p, Req_020a9d34 *r);
void *func_0209c67c(u32 size);

int func_020a9d34(u8 **p, Req_020a9d34 *r, const char *s) {
    u8 *o = *p;
    Pair_020a9d34 h;
    Ctx_020a9d34 *x;
    int ret;
    if (func_020abc18(p, s, 1)) {
        return 4;
    }
    if (func_020e392c(s, data_02111094, 5) != 0) {
        func_020abe6c(p, 1, data_02111048);
        func_020a5dac(p, 3, 1);
        return 3;
    }
    h = r->h;
    if (h.a != 0) {
        x = func_0209c67c(8);
        if (x == 0) {
            func_020abe88(p, data_02111084);
            return 1;
        }
        x->b = *(u32 *)(o + 0x1a0);
        x->a = 0;
        ret = func_020a5e08(p, h, x, r, 0);
        if (ret != 0) {
            return ret;
        }
    }
    func_020a8c10(p, r);
    return 0;
}

#pragma thumb reset
