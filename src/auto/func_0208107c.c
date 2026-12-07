/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202dc[];
void func_0208100c();
s32 func_0207f11c();

void func_0208107c(void) {
    s32 t0 = (*(u8 *)data_021202dc + 0x1);
    *(u8 *)data_021202dc = t0;
    if ((u32)*(u8 *)data_021202dc >= (u32)0x78) {
        func_0207f11c((u32)func_0208100c, t0);
    }
}

#pragma thumb reset
