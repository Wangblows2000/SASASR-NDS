// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 ModsFileStream_Init(u8 *p0, u8 *p1) {
    *(u32 *)((u8 *)p0 + 0xc) = p1;
    *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p1 + 0x28) - *(u32 *)((u8 *)p1 + 0x24));
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + 0x2c) - *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + 0x24));
    *(u8 *)((u8 *)p0 + 0x10) = 0;
    return 1;
}
