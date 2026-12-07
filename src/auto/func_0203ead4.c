/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02115494[];
s32 func_020c181c();

void func_0203ead4(s32 p0) {
    func_020c181c(data_02115494, p0);
}

#pragma thumb reset
