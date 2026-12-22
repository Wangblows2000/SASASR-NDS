#include <nitro/types.h>

extern u8 data_02118c50[]; /* the object */
extern u8 data_02118c5c[]; /* destructor list node */
void func_02065320(void *self); /* constructor */
void func_0206532c(void *self); /* destructor */
void func_020ea304(void *obj, void (*dtor)(void *), void *node);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ec1b8(void)
{
    func_02065320(data_02118c50);
    func_020ea304(data_02118c50, func_0206532c, data_02118c5c);
}
#pragma thumb reset
#pragma section init end
