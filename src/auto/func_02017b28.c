/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021149bc[];
extern u8 data_021149c0[];
extern u8 data_02104344[];
s32 func_0203b000();

void func_02017b28(u8 *p0) {
    if ((*(u32 *)data_021149bc & 1) == 0) {
        s32 t0 = func_0203b000(data_021149c0, data_02104344);
        *(u32 *)data_021149c0 = t0;
        *(u32 *)data_021149bc = (*(u32 *)data_021149bc | 1);
    }
    *(u32 *)p0 = *(u32 *)data_021149c0;
}

#pragma thumb reset
