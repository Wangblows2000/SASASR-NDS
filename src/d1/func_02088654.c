// bss: 0x02120360-0x02120364
#include <nitro/types.h>
#define data_02120360 data_02120360_ext
#include <w29/wm360.h>
#undef data_02120360

#pragma thumb on

UnkStruct_02120360 *data_02120360 = 0;
s32 func_020de874(void);
void func_0208d650(void *p);

void func_02088654(void) {
    if (data_02120360 != NULL) {
        while (func_020de874() != 0x8000) {
        }
        func_0208d650(&data_02120360);
    }
}

#pragma thumb reset
