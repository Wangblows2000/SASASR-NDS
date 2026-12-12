#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 a;
    u32 b;
} Pair_020a9bc0;

typedef struct {
    u8 pad0[0xc];
    Pair_020a9bc0 h;
} Node_020a9bc0;

typedef struct {
    s32 f0;
    s32 f4;
} Req_020a9bc0;

extern char data_02111040[];
extern char data_02111048[];
extern char data_02111078[];
extern char data_02111084[];

BOOL func_020abc18(u8 **p, const char *msg, s32 a);
int func_020e392c(const char *a, const char *b, u32 n);
void func_020abe6c(u8 **p, s32 code, const char *msg);
void func_020a5dac(u8 **p, u32 a, s32 type);
BOOL func_020abca8(const char *src, const char *key, char *dst, int n);
int func_020e49ac(const char *s);
void *func_0209c67c(u32 size);
void func_020abe88(void *p, const char *msg);
int func_020a5e08(u8 **p, Pair_020a9bc0 h, void *ctx, Node_020a9bc0 *it, s32 type);
void func_020a8c10(u8 **p, Node_020a9bc0 *n);

int func_020a9bc0(u8 **p, Node_020a9bc0 *node, const char *msg) {
    char buf[0x10];
    Pair_020a9bc0 h;
    Req_020a9bc0 *r;
    s32 v;
    int ret;
    if (func_020abc18(p, msg, 1))
        return 4;
    if (func_020e392c(msg, data_02111040, 5) != 0) {
        func_020abe6c(p, 1, data_02111048);
        func_020a5dac(p, 3, 1);
        return 3;
    }
    if (!func_020abca8(msg, data_02111078, buf, 0x10)) {
        func_020abe6c(p, 1, data_02111048);
        func_020a5dac(p, 3, 1);
        return 3;
    }
    v = func_020e49ac(buf);
    h = node->h;
    if (h.a != 0) {
        r = func_0209c67c(8);
        if (r == 0) {
            func_020abe88(p, data_02111084);
            return 1;
        }
        r->f4 = v;
        r->f0 = 0;
        ret = func_020a5e08(p, h, r, node, 0);
        if (ret != 0)
            return ret;
    }
    func_020a8c10(p, node);
    return 0;
}

#pragma thumb reset
