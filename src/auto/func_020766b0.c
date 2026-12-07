// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211ead4[];
s32 func_02077bd4();
extern u8 data_0211dd74[];
extern u8 data_0211dd98[];
extern u8 data_0211dd94[];

void func_020766b0(u8 *p0) {
    func_02077bd4(data_0211ead4, 0, 8);
    *(u32 *)((u8 *)data_0211dd74 + 0x10) = 1;
    func_02077bd4(data_0211dd98, 0, 0x1c);
    *(u32 *)((u8 *)data_0211dd74 + 0x24) = (u32)((u8 *)p0 + 0x6);
    *(u32 *)((u8 *)data_0211dd74 + 0x28) = *(u16 *)((u8 *)p0 + 0x4);
    *(u32 *)((u8 *)data_0211dd74 + 0x2c) = (0xf & *(u16 *)p0);
    *(u8 *)((u8 *)data_0211dd94 + 0x1d) = *(u8 *)((u8 *)p0 + 0x2);
    *(u32 *)((u8 *)data_0211dd74 + 0x30) = 0;
    *(u32 *)((u8 *)data_0211dd74 + 0x34) = 0xc0a80b01;
    *(u8 *)((u8 *)data_0211dd94 + 0x1c) = 0;
}

#pragma thumb reset
