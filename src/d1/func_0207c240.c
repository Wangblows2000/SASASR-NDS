// bss: 0x02120224-0x02120228
#include <nitro/types.h>

#pragma thumb on

typedef struct { void *x0; void *x4; u8 x8; u8 x9; } UnkStruct_02120224;
UnkStruct_02120224 *data_02120224 = 0;
void func_0208e3e0(int a, void *b);
void func_0208ddfc(void *a);
void func_0208d650(void **pp);

void func_0207c240(void) {
    func_0208e3e0(1, data_02120224->x0);
    func_0208ddfc(data_02120224->x4);
    func_0208d650((void **)&data_02120224);
}

#pragma thumb reset
