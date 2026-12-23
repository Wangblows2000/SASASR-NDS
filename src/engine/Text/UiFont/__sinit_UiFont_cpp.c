#include <nitro/types.h>

extern u8 gUiFonts[]; /* the object */
extern u8 sUiFontsDtorNode[]; /* destructor list node */
void UiFontList_ctor(void *self); /* constructor */
void UiFontList_dtor(void *self); /* destructor */
void __register_global_object(void *obj, void (*dtor)(void *), void *node);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_UiFont_cpp(void)
{
    UiFontList_ctor(gUiFonts);
    __register_global_object(gUiFonts, UiFontList_dtor, sUiFontsDtorNode);
}
#pragma thumb reset
#pragma section init end
