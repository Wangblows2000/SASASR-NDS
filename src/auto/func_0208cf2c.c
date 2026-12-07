/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208e024();
extern u8 data_021203a0[];
s32 func_0208cb60();

void func_0208cf2c(u8 *p0) {
    func_0208e024(*(u32 *)((u8 *)p0 + 0x28));
    func_0208cb60(*(u32 *)((u8 *)*(u32 *)data_021203a0 + 0x670), p0);
}

#pragma thumb reset
