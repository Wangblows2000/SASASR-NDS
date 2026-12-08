#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
} UnkBits_020700d4;

s32 func_020b53b4(void);
void func_02070258(s32 v);
void func_020b5108(void);
void func_020b527c(void);
void func_020b52fc(void);
void func_0206f268(s32 st);

u32 func_020700d4(void) {
    u8 *o = (u8 *)func_0206f1cc(0x10);
    u32 r = 9;
    switch (func_020b53b4()) {
    case 3:
        r = o[0xd0e];
        if (((UnkBits_020700d4 *)(o + 0xd0c))->b6 == 1) {
            (o + o[0xd13] * 4)[0x444] = 0;
            r = 7;
        } else if (r >= 3 && r <= 5) {
            func_02070258(r);
        }
        break;
    case 6:
        func_020b5108();
        break;
    case 9:
        func_020b527c();
        break;
    case 12:
        func_020b52fc();
        func_0206f268(4);
        r = 0x11;
        break;
    case 11:
        func_0206f268(0);
        r = 0x11;
        break;
    }
    return r;
}

#pragma thumb reset
