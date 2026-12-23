#include <nitro/types.h>

s32 atoi(const char *s);
double atof(const char *s);
s32 sprintf(char *dst, const char *fmt, ...);

#pragma thumb on
void Script_FormatArgs(const char **args, char *out, s32 size)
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
            sprintf(buf, spec, atoi(args[k]));
            break;
        case 'i':
            sprintf(buf, spec, atoi(args[k]));
            break;
        case 'f':
            sprintf(buf, spec, atof(args[k]));
            break;
        case 's':
            sprintf(buf, spec, args[k]);
            break;
        case 'x':
            sprintf(buf, spec, atoi(args[k]));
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
