/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129a48[];
s32 func_020d7d30();
void func_020d7d98();
s32 func_020d6360();
s32 func_020d649c();

void func_020d7d48(void) {
    if (*(u16 *)data_02129a48 == 0) {
        *(u16 *)data_02129a48 = 1;
        func_020d7d30(0);
        *(u32 *)((u8 *)data_02129a48 + 0x8) = 0;
        *(u32 *)((u8 *)data_02129a48 + 0xc) = 0;
        *(volatile u16 *)0x4000102 = 0;
        *(volatile u16 *)0x4000100 = 0;
        *(volatile u16 *)0x4000102 = 0xc1;
        func_020d6360(8, (u32)func_020d7d98);
        func_020d649c(8);
        *(u32 *)((u8 *)data_02129a48 + 0x4) = 0;
    }
}

#pragma thumb reset
