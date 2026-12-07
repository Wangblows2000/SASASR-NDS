/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc24();
s32 func_0208d33c();
extern u8 data_021202e0[];
void func_02081160();
s32 func_0207f11c();

void func_02081118(void) {
    func_0208cc24(2, 0, 0x15, 8);
    func_0208d33c(0, 0x15);
    if (*(u8 *)data_021202e0 != 0) {
        func_0208cc24(2, 1, 1, 8);
        func_0208d33c(1, 1);
    }
    func_0207f11c((u32)func_02081160);
}

#pragma thumb reset
