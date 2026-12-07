/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208d638();
extern u8 data_02120350[];
s32 func_020d5104();
void func_02088140();
s32 func_0208e360();

void func_02088098(s32 p0) {
    s32 t0 = func_0208d638(0x608, 4);
    *(u32 *)data_02120350 = t0;
    func_020d5104(p0, (t0 + 0x4), 0x600);
    s32 t1 = func_0208e360(1, (u32)func_02088140, 0, 0x78);
    *(u32 *)*(u32 *)data_02120350 = t1;
}

#pragma thumb reset
