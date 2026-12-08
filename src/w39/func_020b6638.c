#include <nitro/types.h>

#pragma thumb on

void func_020b5620(int s);
void func_020b6218(void);
void func_020b55c0(int a, void *b, int c, int d);

void func_020b6638(u16 *m) {
    switch (m[1]) {
    case 0:
        func_020b5620(3);
        func_020b55c0(0, 0, 0, 0x3c5);
        break;
    case 1:
        func_020b6218();
        break;
    case 2:
    case 3:
    case 4:
    default:
        func_020b5620(11);
        func_020b55c0(7, 0, 0, 0x3d5);
        break;
    }
}

#pragma thumb reset
