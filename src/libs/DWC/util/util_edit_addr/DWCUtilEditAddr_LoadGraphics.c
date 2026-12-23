/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210deb0[];
void GX_LoadOBJPltt();
s32 DWCUtil_LoadGraphic();
extern u8 data_0210dec4[];
void GX_LoadBG2Char();
extern u8 data_0210dedc[];
void GX_LoadBGPltt();
extern u8 data_0210def4[];
void GX_LoadBG2Scr();

void DWCUtilEditAddr_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210deb0, (u32)GX_LoadOBJPltt);
    DWCUtil_LoadGraphic(data_0210dec4, (u32)GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210dedc, (u32)GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210def4, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = (2 | (*(volatile u16 *)0x4000008 & ~3));
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

#pragma thumb reset
