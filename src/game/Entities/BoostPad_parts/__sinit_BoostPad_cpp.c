#include <nitro/types.h>
#include "game/Entities/BoostPad.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_BoostPad_cpp(void)
{
    ((s32 *)sBoostPadTexAnim)[1] = 0;
    ((s32 *)sBoostPadTexAnim)[2] = 0;
}
#pragma thumb reset
#pragma section init end
