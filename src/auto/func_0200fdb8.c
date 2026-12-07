/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114654[];
extern u8 data_02114650[];
extern u8 data_02103f70[];
s32 func_0203b000();

void func_0200fdb8(u8 *p0) {
    if ((*(u32 *)data_02114654 & 1) == 0) {
        s32 t0 = func_0203b000(data_02114650, data_02103f70);
        *(u32 *)data_02114650 = t0;
        *(u32 *)data_02114654 = (*(u32 *)data_02114654 | 1);
    }
    *(u32 *)p0 = *(u32 *)data_02114650;
}

#pragma thumb reset
