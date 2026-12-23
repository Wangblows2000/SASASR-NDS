/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210e1f8[];
void GX_LoadBG2Char();
s32 DWCUtil_LoadGraphic();
extern u8 data_0210e210[];
void GX_LoadBGPltt();
extern u8 data_0210e228[];
void GX_LoadBG2Scr();

void DWCUtilUsbGuide_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210e1f8, (u32)GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210e210, (u32)GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210e228, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

#pragma thumb reset
