// bss: 0x02120280-0x02120284
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0[4];
    void *f10[10];
    void *f38[2];
    u32 f40[2];
    u32 f48[4];
} UnkStruct_02120280;

UnkStruct_02120280 *data_02120280 = 0;
void func_0208e3c8(s32 a, void *task);
void func_0208c7f0(u32 h);
void func_0208cf2c(u32 h);
void func_0208ddfc(void *p);
void func_0208d650(void **p);

void func_0207eb8c(void *task) {
    s32 i;
    func_0208e3c8(0, task);
    for (i = 0; i < 4; i++) {
        func_0208c7f0(data_02120280->f48[i]);
        func_0208cf2c(data_02120280->f0[i]);
    }
    for (i = 0; i < 2; i++) {
        func_0208c7f0(data_02120280->f40[i]);
    }
    for (i = 0; i < 2; i++) {
        func_0208ddfc(data_02120280->f38[i]);
    }
    for (i = 0; i < 10; i++) {
        func_0208ddfc(data_02120280->f10[i]);
    }
    func_0208d650((void **)&data_02120280);
}

#pragma thumb reset
