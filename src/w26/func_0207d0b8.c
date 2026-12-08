#include <nitro/types.h>

#pragma thumb on

extern u8 *data_0212027c;
void func_0208ca1c(void *obj, int a, int *x, int *y);
void func_0207d77c(int a, int b, int y);
void func_0208e3c4(void *task, void (*fn)(void *));
void func_0207da0c(void);
void func_0207d110(void *task);

void func_0207d0b8(void *task) {
    int x;
    int y;
    func_0208ca1c(*(void **)(data_0212027c + 0xfc), 0, &x, &y);
    y -= 0xc;
    if (y > 0xaa) {
        func_0207d77c(data_0212027c[0x11d], 4, y);
        return;
    }
    func_0207d77c(data_0212027c[0x11d], 4, 0xaa);
    func_0207da0c();
    func_0208e3c4(task, func_0207d110);
}

#pragma thumb reset
