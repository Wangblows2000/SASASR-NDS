#include <nitro/types.h>

#pragma thumb on

extern void **data_02120270;
void func_0207ca58(void);
void *func_0208cadc(int a, int b, int c);
void func_0208c9d8(void *obj, int a, int b);
void func_0208c940(void *obj, int a, int x, int y);

void func_0207c9d0(int x0, int x1, int y0, int y1) {
    int i;
    int id = 6;
    func_0207ca58();
    for (i = 0; i < 4; i++) {
        data_02120270[i] = func_0208cadc(0, id, 1);
        func_0208c9d8(data_02120270[i], -1, 1);
        id++;
    }
    func_0208c940(data_02120270[0], -1, x0, y0);
    func_0208c940(data_02120270[1], -1, x1, y0);
    func_0208c940(data_02120270[2], -1, x0, y1);
    func_0208c940(data_02120270[3], -1, x1, y1);
}

#pragma thumb reset
