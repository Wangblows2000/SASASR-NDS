#include <nitro/types.h>

extern u8 gUiObjects[]; /* the object */
extern u8 sUiObjectsDtorNode[]; /* destructor list node */
void UiObjectRegistry_ctor(void *self); /* constructor */
void UiObjectRegistry_dtor(void *self); /* destructor */
void __register_global_object(void *obj, void (*dtor)(void *), void *node);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_UiObjectRegistry_cpp(void)
{
    UiObjectRegistry_ctor(gUiObjects);
    __register_global_object(gUiObjects, UiObjectRegistry_dtor, sUiObjectsDtorNode);
}
#pragma thumb reset
#pragma section init end
