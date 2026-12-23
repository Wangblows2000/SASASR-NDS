#include <nitro/types.h>
#include "engine/Sprite/CellInfo.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_CellInfo_cpp(void)
{
    (*(s32 *)&sCellInfoTree) = 0;
}
#pragma thumb reset
#pragma section init end
