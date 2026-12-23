#include <nitro/types.h>

extern u8 gUiResourceHandlers[]; /* the object */
extern u8 sUiResourceHandlersDtorNode[]; /* destructor list node */
void UiResourceHandlerMap_ctor(void *self); /* constructor */
void UiResourceHandlerMap_dtor(void *self); /* destructor */
void __register_global_object(void *obj, void (*dtor)(void *), void *node);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_UiResourceHandlers_cpp(void)
{
    UiResourceHandlerMap_ctor(gUiResourceHandlers);
    __register_global_object(gUiResourceHandlers, UiResourceHandlerMap_dtor, sUiResourceHandlersDtorNode);
}
#pragma thumb reset
#pragma section init end
