/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e011c[];
extern u8 data_027e009c[];
s32 func_020c6124();
extern u8 data_027e00ec[];

void func_020393a8(void) {
    if (*(u32 *)((u8 *)data_027e011c + 0x68) != 0) {
        func_020c6124(*(u32 *)data_027e009c, ((u8 *)data_027e009c + 0x4), 0x30);
        *(u32 *)((u8 *)data_027e011c + 0x68) = 0;
        return;
    }
    func_020c6124(*(u32 *)((u8 *)data_027e009c + 0x50), ((u8 *)data_027e00ec + 0x4), 0x1c);
}

#pragma thumb reset
