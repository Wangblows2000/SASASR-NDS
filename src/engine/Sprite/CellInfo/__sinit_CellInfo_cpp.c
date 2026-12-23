#include <nitro/types.h>

extern s32 sCellInfoTree;

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_CellInfo_cpp(void)
{
    sCellInfoTree = 0;
}
#pragma thumb reset
#pragma section init end
