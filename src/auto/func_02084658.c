/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020882d4();
s32 func_0208cd54();
void func_02084670();
s32 func_0207f11c();

void func_02084658(void) {
    func_020882d4();
    func_0208cd54(8);
    func_0207f11c((u32)func_02084670);
}

#pragma thumb reset
