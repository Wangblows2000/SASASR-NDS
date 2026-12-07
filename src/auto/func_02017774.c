/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021149b4[];
extern u8 data_021149b8[];
extern u8 data_02104218[];
s32 func_0203b000();

void func_02017774(u8 *p0) {
    if ((*(u32 *)data_021149b4 & 1) == 0) {
        s32 t0 = func_0203b000(data_021149b8, data_02104218);
        *(u32 *)data_021149b8 = t0;
        *(u32 *)data_021149b4 = (*(u32 *)data_021149b4 | 1);
    }
    *(u32 *)p0 = *(u32 *)data_021149b8;
}

#pragma thumb reset
