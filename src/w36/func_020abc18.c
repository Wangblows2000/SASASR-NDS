#include <nitro/types.h>

#pragma thumb on

extern char data_021114f0[];
extern char data_021114f8[];
extern char data_02111500[];
extern char data_0211150c[];

s32 func_020e392c(const void *a, const void *b, u32 n);
BOOL func_020abca8(const char *src, const char *key, char *dst, int n);
int func_020e49ac(const char *s);
char *func_020e3a28(const char *s, const char *sub);
void func_020a5dac(void *p, u32 a, s32 type);

BOOL func_020abc18(u8 **p, const char *s, s32 flag) {
    u8 *o = *p;
    char buf[0x10];
    if (func_020e392c(s, data_021114f0, 7) == 0) {
    if (func_020abca8(s, data_021114f8, buf, 0x10)) {
        *(s32 *)(o + 0x5b8) = func_020e49ac(buf);
    }
    if (!func_020abca8(s, data_02111500, (char *)o, 0x100)) {
            o[0] = 0;
        }
        if (flag) {
            BOOL b = func_020e3a28(s, data_0211150c) != 0 ? TRUE : FALSE;
            func_020a5dac(p, 4, b ? 1 : 0);
        }
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
