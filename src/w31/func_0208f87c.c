#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

BOOL func_02090e28(void);
s32 func_020754c8(u32, u32, char *, u32);
s32 func_0208fda4(s32, u32, const char *);

BOOL func_0208f87c(u32 a0, u32 a1) {
    char buf[0x100];
    s32 n;
    BOOL r;
    if (data_0212043c.ctx == 0 || !func_02090e28()) {
        return FALSE;
    }
    n = func_020754c8(a0, a1, buf, 0xff);
    if (n == -1) {
        return FALSE;
    }
    r = FALSE;
    buf[n] = 0;
    if (func_0208fda4(-1, 0, buf) == 0) {
        r = TRUE;
    }
    return r;
}

#pragma thumb reset
