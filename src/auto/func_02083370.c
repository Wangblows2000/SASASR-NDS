/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210deb0[];
void func_020cef10();
s32 func_0207c7f0();
extern u8 data_0210dec4[];
void func_020cf2ec();
extern u8 data_0210dedc[];
void func_020cee90();
extern u8 data_0210def4[];
void func_020cf154();

void func_02083370(void) {
    func_0207c7f0(data_0210deb0, (u32)func_020cef10);
    func_0207c7f0(data_0210dec4, (u32)func_020cf2ec);
    func_0207c7f0(data_0210dedc, (u32)func_020cee90);
    func_0207c7f0(data_0210def4, (u32)func_020cf154);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = (2 | (*(volatile u16 *)0x4000008 & ~3));
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

#pragma thumb reset
