/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020661a0();
s32 func_02062ec4();
s32 func_02063160();

s32 func_02065578(u8 *p0) {
    *(u8 *)p0 = 0;
    *(u8 *)((u8 *)p0 + 0x1) = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x1c) = 0;
    *(u32 *)((u8 *)p0 + 0x20) = 0;
    *(u32 *)((u8 *)p0 + 0x24) = 0;
    *(u32 *)((u8 *)p0 + 0x28) = 0;
    *(u32 *)((u8 *)p0 + 0x2c) = 0;
    *(u32 *)((u8 *)p0 + 0x30) = 0;
    *(u32 *)((u8 *)p0 + 0x34) = 0;
    *(u32 *)((u8 *)p0 + 0x38) = 0;
    *(u32 *)((u8 *)p0 + 0x3c) = 0;
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    *(u32 *)((u8 *)p0 + 0x44) = 0;
    *(u32 *)((u8 *)p0 + 0x48) = 0;
    func_020661a0(((u8 *)p0 + 0x2a4));
    func_02062ec4(((u8 *)p0 + 0x2ac));
    func_02063160(((u8 *)p0 + 0x2b4));
    return (s32)p0;
}

#pragma thumb reset
