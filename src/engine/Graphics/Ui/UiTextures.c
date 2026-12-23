#include <nitro/types.h>
#include "engine/Graphics/Ui/UiTextures.h"
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiTextureList.h"
#include "libs/Runtime/cplus/exception_support.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_UiTextures_cpp(void)
{
    UiTextureList_ctor(gUiTextures);
    __register_global_object((s32)gUiTextures, (s32)UiTextureList_dtor, sUiTexturesDtorNode);
}
#pragma thumb reset
#pragma section init end
