#include <nitro/types.h>

extern u8 gUiSceneManager[]; /* the object */
extern u8 sUiSceneManagerDtorNode[]; /* destructor list node */
void UiSceneManager_ctor(void *self); /* constructor */
void UiSceneManager_dtor(void *self); /* destructor */
void __register_global_object(void *obj, void (*dtor)(void *), void *node);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_UiSceneManager_cpp(void)
{
    UiSceneManager_ctor(gUiSceneManager);
    __register_global_object(gUiSceneManager, UiSceneManager_dtor, sUiSceneManagerDtorNode);
}
#pragma thumb reset
#pragma section init end
