/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120274[];
s32 func_0208d650();

void func_0207cad0(void) {
    func_0208d650(data_02120274);
}

#pragma thumb reset
