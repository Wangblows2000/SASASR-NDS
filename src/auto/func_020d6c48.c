/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129708[];
s32 func_020d6f78();
s32 func_020d7304();
s32 func_020d68f0();
s32 func_020d6984();
s32 func_020d6d60();
s32 func_020d6f9c();
s32 func_020d6ddc();
s32 func_020d86f4();

void func_020d6c48(void) {
    s32 t0 = *(u32 *)*(u32 *)((u8 *)data_02129708 + 0x8);
    func_020d6f78(*(u32 *)((u8 *)data_02129708 + 0x8));
    func_020d7304(t0);
    s32 t1 = *(u32 *)((u8 *)t0 + 0x78);
    if (t1 != 0) {
        func_020d68f0(t1, t0);
    }
    func_020d6984(t0);
    *(u32 *)((u8 *)t0 + 0x64) = 2;
    func_020d6d60((t0 + 0x9c));
    func_020d6f9c();
    func_020d6ddc();
    func_020d86f4();
}

#pragma thumb reset
