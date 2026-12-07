/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114fcd[];
extern u8 data_02118c0c[];
s32 func_02064b48();
extern u8 data_02118c80[];
s32 func_020655c8();
s32 func_0204b7d4();

void func_0203b248(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0xc) != 0) {
        *(u32 *)((u8 *)p0 + 0x8) = *(u32 *)((u8 *)p0 + (*(u32 *)((u8 *)p0 + 0x10) << 2));
    }
    if (*(u8 *)data_02114fcd != 0) {
        func_02064b48(data_02118c0c);
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        if (*(u8 *)((u8 *)p0 + 0xc) != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
            *(u8 *)((u8 *)p0 + 0xc) = 0;
        }
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x8) + 0xc))(*(u32 *)((u8 *)p0 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x8) + 0xc));
    }
    func_020655c8(data_02118c80, *(u32 *)((u8 *)p0 + 0x18));
    func_0204b7d4();
}

#pragma thumb reset
