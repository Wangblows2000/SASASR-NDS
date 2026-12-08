#include <nitro/types.h>

#pragma thumb on

extern char data_02110e48[];
void func_020d680c(char *dst, const char *fmt, ...);
int func_020a59ac(void *p, void *c, const char *s);

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} Ver_020a97a0;

int func_020a97a0(void *p, void *c, int a2, Ver_020a97a0 *v) {
    char buf[0x40];
    u32 b = v->b;
    u32 a = v->a;
    u32 cc = v->c;
    if (v == 0)
        return 3;
    func_020d680c(buf, data_02110e48, a2, a, b, cc);
    return func_020a59ac(p, c, buf);
}

#pragma thumb reset
