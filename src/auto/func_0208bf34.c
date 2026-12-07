/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208c0fc();
void func_0208c0d0();
s32 func_0208b730();
extern u8 data_02120388[];

void func_0208bf34(void) {
    func_0208c0fc();
    func_0208b730((u32)func_0208c0d0);
    *(u8 *)((u8 *)*(u32 *)data_02120388 + 0xa90) = 8;
}

#pragma thumb reset
