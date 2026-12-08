#include <nitro/types.h>

#pragma thumb on

s32 func_020b53b4(void);
void func_020b4f60(void);
void func_020b5044(void);
void func_020b5108(void);
void func_020b527c(void);
void func_020b52fc(void);
void func_0206f268(s32 a);

s32 func_0206e828(void) {
    s32 r;
    switch (func_020b53b4()) {
    case 0:
        return 1;
    case 1:
        func_020b4f60();
        break;
    case 3:
        func_020b5044();
        break;
    case 6:
        func_020b5108();
        break;
    case 9:
        func_020b527c();
        break;
    case 12:
        func_020b52fc();
        break;
    case 11:
        r = 0;
        func_0206f268(r);
        return r - 1;
    }
    return 0;
}

#pragma thumb reset
