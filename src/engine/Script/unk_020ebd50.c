#include <nitro/types.h>
#include "engine/Script/unk_020ebd50.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ebd50(void)
{
    data_02118abc = 0;
}
#pragma thumb reset
#pragma section init end
