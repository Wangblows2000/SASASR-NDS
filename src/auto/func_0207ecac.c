/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02077f3c();
extern u8 data_02120284[];
s32 func_02088ee0();
extern u8 data_02120288[];
s32 func_0208d650();

void func_0207ecac(s32 p0) {
    func_02077f3c();
    if ((s32)p0 != 0) {
        s32 t0 = *(u32 *)((u8 *)data_02120284 + 0x4);
        s32 t1 = *(u8 *)((u8 *)*(u32 *)((u8 *)data_02120284 + 0x4) + 0x116);
        if (t1 == 0) {
            s32 t2 = *(u8 *)data_02120284;
            if (t2 == 1) {
                func_02088ee0((t0 + 0x117), t2, t1, t0);
            }
        }
    }
    func_0208d650(data_02120288);
}

#pragma thumb reset
