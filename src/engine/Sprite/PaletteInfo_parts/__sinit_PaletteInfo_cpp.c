#include <nitro/types.h>
#include "engine/Sprite/PaletteInfo.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_PaletteInfo_cpp(void)
{
    (*(s32 *)&sPaletteInfoTree) = 0;
}
#pragma thumb reset
#pragma section init end
