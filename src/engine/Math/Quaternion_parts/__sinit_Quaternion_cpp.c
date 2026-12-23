#include <nitro/types.h>
#include "engine/Math/Quaternion.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_Quaternion_cpp(void)
{
    ((s32 *)&sQuatConstants)[4] = 0;
    ((s32 *)&sQuatConstants)[5] = 0;
    ((s32 *)&sQuatConstants)[6] = 0;
    ((s32 *)&sQuatConstants)[7] = 0x1000;
    ((s32 *)&sQuatConstants)[8] = 0;
    ((s32 *)&sQuatConstants)[9] = 0;
    ((s32 *)&sQuatConstants)[10] = 0;
    ((s32 *)&sQuatConstants)[11] = 0;
}
#pragma thumb reset
#pragma section init end
