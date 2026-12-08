// bss: 0x02120404-0x02120408
#include <nitro/types.h>
#include <w31/lay.h>

#pragma thumb on

void func_0208dcb8(u32);
void func_0208cb4c(u32);
void func_0208d650(void *);
UnkStruct_02120404 *data_02120404 = 0;

void func_0208e2cc(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        func_0208dcb8(data_02120404[i].unk8);
        func_0208cb4c(data_02120404[i].unk0);
    }
    func_0208d650(&data_02120404);
}

#pragma thumb reset
