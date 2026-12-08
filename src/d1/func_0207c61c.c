// bss: 0x02120228-0x0212022c
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *obj[2];
    void *x8;
    void *xc;
    void *x10;
} UnkStruct_02120228;
UnkStruct_02120228 *data_02120228 = 0;
void func_0208e3c8(int a, void *task);
void func_0208c7f0(void *obj);
void func_0208d650(void **pp);

void func_0207c61c(void *task) {
    int i;
    func_0208e3c8(0, task);
    if (data_02120228->x10 != NULL) {
        func_0208e3c8(0, data_02120228->x10);
    }
    for (i = 0; i < 2; i++) {
        if (data_02120228->obj[i] != NULL) {
            func_0208c7f0(data_02120228->obj[i]);
        }
    }
    func_0208c7f0(data_02120228->x8);
    func_0208d650((void **)&data_02120228);
}

#pragma thumb reset
