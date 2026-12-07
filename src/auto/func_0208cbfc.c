/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212039c[];
s32 func_0208d650();

void func_0208cbfc(void) {
    func_0208d650(data_0212039c);
}

#pragma thumb reset
