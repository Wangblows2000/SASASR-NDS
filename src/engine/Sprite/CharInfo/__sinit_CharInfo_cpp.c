#include <nitro/types.h>

extern s32 sCharInfoTree;

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_CharInfo_cpp(void)
{
    sCharInfoTree = 0;
}
#pragma thumb reset
#pragma section init end
