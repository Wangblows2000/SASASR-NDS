#include <nitro/types.h>
#include "game/AllStar/ASFXProp.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_ASFXProp_cpp(void)
{
    sAsfxScales[0] = 0x1800;
    sAsfxScales[1] = 0x1800;
    sAsfxScales[2] = 0x2333;
    sAsfxScales[3] = 0x1800;
    sAsfxScales[4] = 0x2000;
    sAsfxScales[5] = 0x1b33;
    sAsfxScales[6] = 0x1800;
    sAsfxScales[7] = 0x1800;
    sAsfxScales[8] = 0x1800;
    sAsfxScales[9] = 0x1000;
    sAsfxScales[10] = 0x1000;
    sAsfxScales[11] = 0x1000;
    sAsfxScales[12] = 0x1b33;
    sAsfxScales[13] = 0x1800;
    sAsfxScales[14] = 0x1800;
    sAsfxScales[15] = 0x1800;
    sAsfxScales[16] = 0x1800;
    sAsfxScales[17] = 0x1800;
    sAsfxScales[18] = 0x1800;
    sAsfxScales[19] = 0x1000;
}
#pragma thumb reset
#pragma section init end
