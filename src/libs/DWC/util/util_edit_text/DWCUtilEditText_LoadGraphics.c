/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210de14[];
void GX_LoadOBJPltt();
s32 DWCUtil_LoadGraphic();
extern u8 data_0210de28[];
void GX_LoadBG2Char();
extern u8 data_0210de40[];
void GX_LoadBGPltt();
extern u8 data_0210de58[];
void GX_LoadBG2Scr();

void DWCUtilEditText_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210de14, (u32)GX_LoadOBJPltt);
    DWCUtil_LoadGraphic(data_0210de28, (u32)GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210de40, (u32)GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210de58, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = (2 | (*(volatile u16 *)0x4000008 & ~3));
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

#pragma thumb reset
