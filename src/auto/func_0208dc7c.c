/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208e2fc();
extern u8 data_027e0000[];

void func_0208dc7c(void) {
    func_0208e2fc(1);
    *(u32 *)((u8 *)data_027e0000 + 0x3ff8) = (*(u32 *)((u8 *)data_027e0000 + 0x3ff8) | 1);
}

#pragma thumb reset
