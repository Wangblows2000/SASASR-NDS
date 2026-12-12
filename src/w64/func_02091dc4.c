#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

extern char data_0210ebd0[];
extern char data_0210ebd8[];
u32 func_020e378c(const char *);
s32 func_020e1324(const char *, const char *, u32);
char *func_020e3954(const char *, s32);
char *func_020e3818(char *, const char *, u32);
s32 func_020e4670(const char *s, char **end, s32 base);
void func_02093f04(u32, u32, char *);

void func_02091dc4(u32 a0, u32 *a1) {
    char buf[12] = {0};
    char *s = (char *)a1[2];
    u32 n;
    UnkCtx_02120454 *p;
    if (func_020e1324(s, data_0210ebd0, func_020e378c(data_0210ebd0)) != 0) {
        return;
    }
    s += func_020e378c(data_0210ebd0);
    n = func_020e3954(s, 'v') - s;
    func_020e3818(buf, s, n);
    if (n > 10) {
        return;
    }
    if (func_020e4670(buf, NULL, 10) != 0x5a) {
        return;
    }
    s += n + 1;
    if (func_020e1324(s, data_0210ebd8, func_020e378c(data_0210ebd8)) != 0) {
        return;
    }
    p = data_02120454.p;
    if (p->state == 4 ||
        (p->state == 5 && (((u8 *)p)[0x364] == 2 || ((volatile u8 *)p)[0x364] == 3))) {
        func_02093f04(a0, a1[0], s + func_020e378c(data_0210ebd8));
    }
}

#pragma thumb reset
