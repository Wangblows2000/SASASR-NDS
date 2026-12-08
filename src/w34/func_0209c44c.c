#include <nitro/types.h>

#pragma thumb on

extern char data_020fdf49[];
extern char data_020fdf4c[];
extern char data_020fdf4f[];

void func_0209c2a0(const char *in, char *out, s32 n);

void func_0209c44c(const char *in, char *out, s32 len, s32 mode) {
    const char *tbl;
    char *start = out;
    char *end;
    s32 n;
    s32 c;

    n = len;
    switch (mode) {
    case 1:
        tbl = data_020fdf49;
        break;
    case 2:
        tbl = data_020fdf4f;
        break;
    default:
        tbl = data_020fdf4c;
        break;
    }
    for (; n > 0; n -= 3) {
        func_0209c2a0(in, out, n < 3 ? n : 3);
        out += 4;
        in += 3;
    }
    end = out;
    c = len % 3;
    if (c == 1) {
        end = out - 2;
    } else if (c == 2) {
        end = out - 1;
    }
    *out = 0;
    while (out > start) {
        out--;
        if (out >= end) {
            c = tbl[2];
        } else {
            c = out[0];
            if (c <= 25) {
                c += 'A';
            } else if (c <= 51) {
                c += 'a' - 26;
            } else if (c <= 61) {
                c -= 4;
            } else if (c == 62) {
                c = tbl[0];
            } else if (c == 63) {
                c = tbl[1];
            } else {
                continue;
            }
        }
        *out = c;
    }
}

#pragma thumb reset
