#include <nitro/types.h>

#pragma thumb on

extern char data_0211148c[];
extern char data_02111494[];

BOOL func_020abca8(const char *src, const char *key, char *dst, int n);
int func_020dae88(const char *s, const char *fmt, ...);
int func_020aba20(void *p, void *v, void *c, s32 n, const char *data);

void func_020aba80(void *p, void *c, u32 unused, const char *src) {
    char buf[0x40];
    s32 z;
    s32 y;
    s32 x;
    if (func_020abca8(src, data_0211148c, buf, 0x40)) {
        if (func_020dae88(buf, data_02111494, &x, &y, &z) == 3) {
            func_020aba20(p, &x, c, 2, 0);
        }
    }
}

#pragma thumb reset
