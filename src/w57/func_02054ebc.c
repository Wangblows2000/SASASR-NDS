#include <nitro/types.h>

s32 func_020e49ac(const char *s);
double func_020e4444(const char *s);
s32 func_020e2a38(char *dst, const char *fmt, ...);

#pragma thumb on
void func_02054ebc(const char **args, char *out, s32 size)
{
    const char *fmt = args[0];
    char *end = out + size - 1;
    s32 k = 1;
    char buf[0x40];
    char spec[0x40];

    while (*fmt != 0) {
        if (out == end) {
            break;
        }
        char c = *fmt++;
        char *p;
        char *q;
        if (c != '%') {
            *out++ = c;
            continue;
        }
        if (*fmt == '%') {
            *out++ = '%';
            fmt++;
            continue;
        }
        p = spec;
        *p++ = '%';
        do {
            c = *fmt++;
            *p++ = c;
        } while (c < 'a' || c > 'z');
        *p = 0;
        buf[0] = 0;
        switch (c) {
        case 'd':
            func_020e2a38(buf, spec, func_020e49ac(args[k]));
            break;
        case 'i':
            func_020e2a38(buf, spec, func_020e49ac(args[k]));
            break;
        case 'f':
            func_020e2a38(buf, spec, func_020e4444(args[k]));
            break;
        case 's':
            func_020e2a38(buf, spec, args[k]);
            break;
        case 'x':
            func_020e2a38(buf, spec, func_020e49ac(args[k]));
            break;
        }
        for (q = buf; *q != 0 && out != end;) {
            *out++ = *q++;
        }
        k++;
    }
    *out = 0;
}
#pragma thumb reset
