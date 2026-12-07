/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202ac[];
s32 func_0208d650();

void func_0207f208(void) {
    func_0208d650(data_021202ac);
}

#pragma thumb reset
