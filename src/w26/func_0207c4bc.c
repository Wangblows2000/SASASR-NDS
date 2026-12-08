#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *obj[2];
    void *x8;
    void *xc;
    void *x10;
    u16 x14;
    s8 x16;
    u8 x17;
} UnkStruct_02120228;
extern UnkStruct_02120228 *data_02120228;
void func_0208e3c4(void *task, void (*fn)(void *));
void func_0207c4ec(void *task);

void func_0207c4bc(void *task) {
    data_02120228->x16 = -1;
    data_02120228->x14++;
    if (data_02120228->x14 >= 4) {
        data_02120228->x14 = 0;
        func_0208e3c4(task, func_0207c4ec);
    }
}

#pragma thumb reset
