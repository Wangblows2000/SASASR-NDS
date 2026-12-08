// bss: 0x02120374-0x02120378
#include <nitro/types.h>
#define data_02120374 data_02120374_ext
#include <w29/wm374.h>
#undef data_02120374

#pragma thumb on

UnkStruct_02120374 *data_02120374 = 0;
void func_020de6e8(u16 *p);
s32 func_020deba4(void (*cb)(void *));
s32 func_020debc8(void (*cb)(void *));
void func_02089b5c(void *msg);
void func_0208e3e0(s32 a, u32 b);
void func_0208d650(void **p);

BOOL func_02089abc(void) {
    data_02120374->f1b94 = 1;
    func_020de6e8(&data_02120374->f13b8);
    if (data_02120374->f13b8 != 2) {
        if (func_020deba4(func_02089b5c) != 2) {
            return FALSE;
        }
        do {
            func_020de6e8(&data_02120374->f13b8);
        } while (data_02120374->f13b8 != 2);
    }
    if (func_020debc8(func_02089b5c) != 2) {
        return FALSE;
    }
    if (data_02120374->f1b90 != 0) {
        func_0208e3e0(0, data_02120374->f1b90);
    }
    while (data_02120374->f1b94 != 2) {
    }
    func_0208d650((void **)&data_02120374);
    return TRUE;
}

#pragma thumb reset
