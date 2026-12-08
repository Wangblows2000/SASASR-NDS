// bss: 0x02120378-0x0212037c
#include <nitro/types.h>
#define data_02120378 data_02120378_ext
#include <w29/obj378.h>
#undef data_02120378

#pragma thumb on

UnkStruct_02120378 *data_02120378 = 0;
extern u8 data_020fde12[];
void func_0208c7f0(u32 h);
void func_0208cf2c(u32 h);
void func_0208e3c8(s32 a, void *task);
void func_0208d650(void **p);

void func_0208a4d8(void *task) {
    s32 i;
    *(vu32 *)0x04000000 &= 0xffff1fff;
    func_0208c7f0(data_02120378->f0);
    func_0208c7f0(data_02120378->f4);
    for (i = 0; i < data_020fde12[data_02120378->f1c]; i++) {
        if (data_02120378->f8[i] != 0) {
            func_0208c7f0(data_02120378->f8[i]);
        }
    }
    func_0208cf2c(data_02120378->f8[2]);
    func_0208e3c8(1, task);
    func_0208d650((void **)&data_02120378);
}

#pragma thumb reset
