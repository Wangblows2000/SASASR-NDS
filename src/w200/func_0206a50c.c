#include <nitro/types.h>

double func_020e6888(double x);
double func_020e6ab0(double x);
double func_020e6ab8(double x, double y);
s32 func_020d680c(char *buf, const char *fmt, ...);
extern char data_0210bf00[];

#pragma thumb on
int func_0206a50c(char *buf, float x)
{
    int e;
    int digits = 6;
    int dot = 0;
    float m;
    float l;
    int n;
    int i;

    if (x == 0.0f || x == -0.0f) {
        m = 0.0f;
        digits = 2;
        x = 0.0f;
        e = 0;
    } else {
        l = (float)func_020e6ab0((float)func_020e6888(x));
        if (l < 0.0f)
            e = (int)l - 1;
        else
            e = (int)l;
        if (e <= 0 && e >= -3) {
            digits = 6 - e;
            m = 1e-7f + (float)func_020e6888(x);
            e = 0;
        } else {
            m = 1e-7f + (float)func_020e6888(x / (float)func_020e6ab8(10.0, (float)e));
            if (e > 0 && e < 6) {
                dot = e;
                if (e == 5)
                    digits++;
                e = 0;
            }
        }
    }
    n = 0;
    if (x < 0.0f)
        buf[n++] = '-';
    for (i = 0; i < digits; i++) {
        buf[n++] = (int)m + '0';
        if (i == dot)
            buf[n++] = '.';
        m -= (float)(int)m;
        m *= 10.0f;
    }
    if (e != 0) {
        buf[n++] = 'e';
        n += func_020d680c(buf + n, data_0210bf00, e);
    } else {
        buf[n] = 0;
    }
    return n;
}
#pragma thumb reset
