/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210fa08[];
extern u8 data_0210fa0c[];
extern u8 data_0210fa20[];
extern u8 data_0210fa64[];
extern u8 data_0210fa70[];

s32 ghiPostGetContentType(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x160);
    if (t0 == 0) {
        return (s32)data_0210fa08;
    }
    if (*(u32 *)((u8 *)t0 + 0x14) != 0) {
        return (s32)data_0210fa0c;
    }
    if (*(u32 *)((u8 *)t0 + 0xc) != 0) {
        return (s32)data_0210fa20;
    }
    if (*(u32 *)((u8 *)t0 + 0x10) != 0) {
        return (s32)data_0210fa64;
    }
    return (s32)data_0210fa70;
}

#pragma thumb reset
