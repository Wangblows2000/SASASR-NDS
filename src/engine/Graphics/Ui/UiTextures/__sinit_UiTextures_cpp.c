#include <nitro/types.h>

extern u8 gUiTextures[]; /* the object */
extern u8 sUiTexturesDtorNode[]; /* destructor list node */
void UiTextureList_ctor(void *self); /* constructor */
void UiTextureList_dtor(void *self); /* destructor */
void __register_global_object(void *obj, void (*dtor)(void *), void *node);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_UiTextures_cpp(void)
{
    UiTextureList_ctor(gUiTextures);
    __register_global_object(gUiTextures, UiTextureList_dtor, sUiTexturesDtorNode);
}
#pragma thumb reset
#pragma section init end
