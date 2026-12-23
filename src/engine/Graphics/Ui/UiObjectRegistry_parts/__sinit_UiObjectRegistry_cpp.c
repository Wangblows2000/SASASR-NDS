#include <nitro/types.h>
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Graphics/Ui/UiGouraudRect.h"
#include "libs/Runtime/cplus/exception_support.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_UiObjectRegistry_cpp(void)
{
    UiObjectRegistry_ctor(((u8 *)&gUiObjects));
    __register_global_object((s32)((u8 *)&gUiObjects), (s32)((void (*)(void *))UiObjectRegistry_dtor), sUiObjectsDtorNode);
}
#pragma thumb reset
#pragma section init end
