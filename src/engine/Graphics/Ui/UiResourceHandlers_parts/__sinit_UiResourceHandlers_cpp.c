#include <nitro/types.h>
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Graphics/Ui/UiPackageManager.h"
#include "libs/Runtime/cplus/exception_support.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_UiResourceHandlers_cpp(void)
{
    UiResourceHandlerMap_ctor(gUiResourceHandlers);
    __register_global_object((s32)gUiResourceHandlers, (s32)UiResourceHandlerMap_dtor, sUiResourceHandlersDtorNode);
}
#pragma thumb reset
#pragma section init end
