/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120380[];
s32 func_020d86f4();
s32 func_0208ad44();
s32 func_0208b500();
extern u8 data_0210e894[];

s32 func_0208b4b0(void) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)data_02120380 + 0x4) + 0x40);
    if (t0 != 7) {
        func_020d86f4(t0);
    }
    func_0208ad44(1);
    s32 t1 = func_0208b500(*(u16 *)(*(u32 *)((u8 *)data_02120380 + 0x4) + 0x60));
    *(u16 *)(*(u32 *)((u8 *)data_02120380 + 0x4) + 0x5c) = t1;
    s32 t2 = *(u32 *)data_02120380;
    if (t2 != 0) {
        ((s32 (*)())t2)(0x8000000, data_0210e894, *(u16 *)(*(u32 *)((u8 *)data_02120380 + 0x4) + 0x5c), t2);
    }
    return *(u16 *)(*(u32 *)((u8 *)data_02120380 + 0x4) + 0x5c);
}

#pragma thumb reset
