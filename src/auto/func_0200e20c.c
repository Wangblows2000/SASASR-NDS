/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02103c84[];
s32 func_0203ebb4();
s32 func_0203f1b8();
extern u8 data_0210320c[];
extern u8 data_027e0188[];
s32 func_02039bd8();
s32 func_02038344();

s32 func_0200e20c(u8 *p0) {
    *(u32 *)p0 = (u32)data_02103c84;
    func_0203ebb4(data_02103c84);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
    if (t0 != 0) {
        *(u8 *)(t0 + 0x28) = 0;
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x10) + 0xc))(*(u32 *)((u8 *)p0 + 0x10), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x10) + 0xc));
        func_0203f1b8(*(u32 *)((u8 *)p0 + 0x10));
        *(u32 *)((u8 *)p0 + 0x10) = 0;
    }
    *(u32 *)p0 = (u32)data_0210320c;
    func_02039bd8(*(u32 *)data_027e0188, p0);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
