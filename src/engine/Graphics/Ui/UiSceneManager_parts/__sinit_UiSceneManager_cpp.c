#include <nitro/types.h>
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "libs/Runtime/cplus/exception_support.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_UiSceneManager_cpp(void)
{
    UiSceneManager_ctor(((u8 *)&gUiSceneManager));
    __register_global_object((s32)((u8 *)&gUiSceneManager), (s32)((void (*)(void *))UiSceneManager_dtor), sUiSceneManagerDtorNode);
}
#pragma thumb reset
#pragma section init end
