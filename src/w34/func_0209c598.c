#include <nitro/types.h>

#pragma thumb on

extern char data_0210f190[];
extern u16 data_02102e5c[];

void func_020e12e0(void *dst, s32 c, u32 n);
s32 func_020d680c(char *dst, const char *fmt, ...);

void func_0209c598(const u8 *data, char *out, u32 len) {
    u32 odd;
    char *ascii;
    u32 c;
    ascii = out + 0x29;
    odd = len & 1;
    func_020e12e0(out, ' ', 0x40);
    while (len--) {
        c = *data++;
        func_020d680c(out, data_0210f190, c);
        if ((c >= 0x80 ? 0 : (data_02102e5c[c] & 0x10)) != 0) {
            *ascii = c;
        } else {
            *ascii = '.';
        }
        ascii++;
        out += 2;
        if ((len & 1) == odd) {
            *out++ = ' ';
        }
    }
    *out = ' ';
    *ascii = 0;
}

#pragma thumb reset
