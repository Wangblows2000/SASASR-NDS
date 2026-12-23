#include <nitro/types.h>
#include "engine/Math/Vector.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_Vector_cpp(void)
{
    gVecOne[12] = 0;
    gVecOne[13] = 0;
    gVecOne[14] = 0;
    gVecOne[9] = 0x1000;
    gVecOne[10] = 0;
    gVecOne[11] = 0;
    gVecOne[6] = 0;
    gVecOne[7] = 0x1000;
    gVecOne[8] = 0;
    gVecOne[3] = 0;
    gVecOne[4] = 0;
    gVecOne[5] = 0x1000;
    gVecOne[0] = 0x1000;
    gVecOne[1] = 0x1000;
    gVecOne[2] = 0x1000;
    gVecOne[15] = 0x800;
    gVecOne[16] = 0x800;
    gVecOne[17] = 0x800;
}
#pragma thumb reset
#pragma section init end
