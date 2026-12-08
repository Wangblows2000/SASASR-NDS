#include <nitro/types.h>

#pragma thumb on

int func_020b36a0(void *o, u32 a, u16 b);
void func_020b3714(void *o, int idx);

int func_020b4994(void *o, u8 *p, int n) {
    u32 a;
    u16 b;
    u8 *d;
    if (n < 6) {
        return 4;
    }
    d = (u8 *)&a;
    d[0] = p[0];
    d[1] = p[1];
    d[2] = p[2];
    d[3] = p[3];
    d = (u8 *)&b;
    d[0] = p[4];
    d[1] = p[5];
    {
        int idx = func_020b36a0(o, a, b);
        if (idx == -1) {
            return 0;
        }
        func_020b3714(o, idx);
    }
    return 0;
}

#pragma thumb reset
