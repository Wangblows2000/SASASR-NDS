#include <nitro/types.h>
#include "engine/Text/UiFont.h"
#include "libs/Runtime/cplus/exception_support.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_UiFont_cpp(void)
{
    UiFontList_ctor(gUiFonts);
    __register_global_object((s32)gUiFonts, (s32)UiFontList_dtor, sUiFontsDtorNode);
}
#pragma thumb reset
#pragma section init end
