/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208c580();
extern u8 data_021202ac[];
s32 func_0208cb60();

void func_0207f24c(u8 *p0) {
    func_0208c580(*(u32 *)((u8 *)p0 + 0x8));
    func_0208cb60(*(u32 *)((u8 *)*(u32 *)data_021202ac + 0x60), p0);
}

#pragma thumb reset
