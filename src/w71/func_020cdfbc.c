#include <nitro/types.h>

#pragma thumb on

extern s16 data_021025b8[];

fx32 func_020cd8e8(fx32 num, fx32 den);

s16 func_020cdfbc(fx32 y, fx32 x) {
    fx32 num;
    s32 base;
    BOOL add;

    if (y > 0) {
        if (x > 0) {
            if (x > y) {
                num = y;
                base = 0;
                add = TRUE;
            } else if (x < y) {
                num = x;
                x = y;
                base = 0x1922;
                add = FALSE;
            } else {
                return 0xc91;
            }
        } else if (x < 0) {
            x = -x;
            if (x < y) {
                num = x;
                x = y;
                base = 0x1922;
                add = TRUE;
            } else if (x > y) {
                num = y;
                base = 0x3244;
                add = FALSE;
            } else {
                return 0x25b3;
            }
        } else {
            return 0x1922;
        }
    } else if (y < 0) {
        y = -y;
        if (x < 0) {
            x = -x;
            if (x > y) {
                num = y;
                base = -0x3244;
                add = TRUE;
            } else if (x < y) {
                num = x;
                x = y;
                base = -0x1922;
                add = FALSE;
            } else {
                return -0x25b3;
            }
        } else if (x > 0) {
            if (x < y) {
                num = x;
                x = y;
                base = -0x1922;
                add = TRUE;
            } else if (x > y) {
                num = y;
                base = 0;
                add = FALSE;
            } else {
                return -0xc91;
            }
        } else {
            return -0x1922;
        }
    } else {
        if (x >= 0) {
            return 0;
        }
        return 0x3244;
    }
    if (x == 0) {
        return 0;
    }
    if (add) {
        return (s16)(base + data_021025b8[func_020cd8e8(num, x) >> 5]);
    } else {
        return (s16)(base - data_021025b8[func_020cd8e8(num, x) >> 5]);
    }
}

#pragma thumb reset
