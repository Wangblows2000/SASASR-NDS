#include <nitro/types.h>

#pragma thumb on

extern void **data_02120270;
extern u8 data_020fd4f0[][2];
void func_0207ca58(void);
void *func_0208cadc(int a, int b, int c);
void func_0208c9d8(void *obj, int a, int b);
void func_0208c940(void *obj, int a, int x, int y);

void func_0207c964(int idx, int x0, int x1, int y) {
    int i;
    func_0207ca58();
    for (i = 0; i < 2; i++) {
        data_02120270[i] = func_0208cadc(0, data_020fd4f0[idx][i], 1);
        func_0208c9d8(data_02120270[i], -1, 1);
    }
    func_0208c940(data_02120270[0], -1, x0, y);
    func_0208c940(data_02120270[1], -1, x1, y);
}

#pragma thumb reset
