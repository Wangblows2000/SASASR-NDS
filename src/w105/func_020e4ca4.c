#include <nitro/types.h>

typedef struct {
    u8 sign;
    u8 pad;
    s16 exp;
    u8 len;
    u8 text[32];
    u8 pad2;
} UnkDec_020e4ca4;

extern void func_020e4c50(UnkDec_020e4ca4 *d, const char *s, int exp);
extern void func_020e4b4c(UnkDec_020e4ca4 *r, const UnkDec_020e4ca4 *a, const UnkDec_020e4ca4 *b);
extern const char data_021140a4[];
extern const char data_021140d4[];
extern const char data_021140fc[];
extern const char data_02114114[];
extern const char data_02114124[];
extern const char data_0211412c[];
extern const char data_02114134[];
extern const char data_0211413c[];
extern const char data_02114144[];
extern const char data_02114148[];
extern const char data_0211414c[];
extern const char data_02114150[];
extern const char data_02114154[];
extern const char data_02114158[];
extern const char data_0211415c[];
extern const char data_02114160[];
extern const char data_02114164[];
extern const char data_02114168[];
extern const char data_0211416c[];
extern const char data_02114170[];
extern const char data_02114174[];

#pragma thumb on
void func_020e4ca4(UnkDec_020e4ca4 *d, int n)
{
    UnkDec_020e4ca4 b;
    UnkDec_020e4ca4 a;

    switch (n) {
    case -64:
        func_020e4c50(d, data_021140a4, -20);
        return;
    case -53:
        func_020e4c50(d, data_021140d4, -16);
        return;
    case -32:
        func_020e4c50(d, data_021140fc, -10);
        return;
    case -16:
        func_020e4c50(d, data_02114114, -5);
        return;
    case -8:
        func_020e4c50(d, data_02114124, -3);
        return;
    case -7:
        func_020e4c50(d, data_0211412c, -3);
        return;
    case -6:
        func_020e4c50(d, data_02114134, -2);
        return;
    case -5:
        func_020e4c50(d, data_0211413c, -2);
        return;
    case -4:
        func_020e4c50(d, data_02114144, -2);
        return;
    case -3:
        func_020e4c50(d, data_02114148, -1);
        return;
    case -2:
        func_020e4c50(d, data_0211414c, -1);
        return;
    case -1:
        func_020e4c50(d, data_02114150, -1);
        return;
    case 0:
        func_020e4c50(d, data_02114154, 0);
        return;
    case 1:
        func_020e4c50(d, data_02114158, 0);
        return;
    case 2:
        func_020e4c50(d, data_0211415c, 0);
        return;
    case 3:
        func_020e4c50(d, data_02114160, 0);
        return;
    case 4:
        func_020e4c50(d, data_02114164, 1);
        return;
    case 5:
        func_020e4c50(d, data_02114168, 1);
        return;
    case 6:
        func_020e4c50(d, data_0211416c, 1);
        return;
    case 7:
        func_020e4c50(d, data_02114170, 2);
        return;
    case 8:
        func_020e4c50(d, data_02114174, 2);
        return;
    }
    func_020e4ca4(&b, (int)(((n & 0x80000000U) >> 31) + n) >> 1);
    func_020e4b4c(d, &b, &b);
    if (n & 1) {
        a = *d;
        if (n > 0)
            func_020e4c50(&b, data_02114158, 0);
        else
            func_020e4c50(&b, data_02114150, -1);
        func_020e4b4c(d, &a, &b);
    }
}
#pragma thumb reset
