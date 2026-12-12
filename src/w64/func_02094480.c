#include <nitro/types.h>

#pragma thumb on

extern char data_0210ec1c[];
extern char data_0210ec20[];
extern char data_0210ec24[];
extern char data_0210ec28[];
extern char data_0210ec2c[];
u8 *func_020996c0(void);
s32 func_020d683c(char *, u32, const char *, ...);
void func_0208f560(const char *, const char *, char *, s32);
void func_0208f588(const char *, const char *, char *, s32);
s32 func_02099778(void);
BOOL func_02099cf4(void);
void func_0208fda4(u32, char *, u32);

void func_02094480(u32 a0) {
    char tmp[16];
    char out[0x24];
    s32 n;
    func_020d683c(tmp + 3, 0xc, data_0210ec1c, func_020996c0()[0x17] + 1);
    func_0208f560(data_0210ec20, tmp + 3, out, 0x2f);
    n = func_02099778();
    if (func_020996c0()[0x15] == 2 && n == 0) {
        n = 1;
    }
    func_020d683c(tmp + 3, 0xc, data_0210ec1c, n);
    func_0208f588(data_0210ec24, tmp + 3, out, 0x2f);
    func_020d683c(tmp + 3, 0xc, data_0210ec1c, 0x5a);
    func_0208f588(data_0210ec28, tmp + 3, out, 0x2f);
    func_020d683c(tmp + 3, 0xc, data_0210ec1c, func_02099cf4() ? 1 : 0);
    func_0208f588(data_0210ec2c, tmp + 3, out, 0x2f);
    func_0208fda4(a0, out, 0);
}

#pragma thumb reset
