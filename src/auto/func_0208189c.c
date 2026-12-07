/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210dd9c[];
void func_020cf2ec();
s32 func_0207c7f0();
extern u8 data_0210ddb4[];
void func_020cee90();
extern u8 data_0210ddcc[];
void func_020cf154();

void func_0208189c(void) {
    func_0207c7f0(data_0210dd9c, (u32)func_020cf2ec);
    func_0207c7f0(data_0210ddb4, (u32)func_020cee90);
    func_0207c7f0(data_0210ddcc, (u32)func_020cf154);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

#pragma thumb reset
