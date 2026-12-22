#include <nitro/types.h>

extern u8 data_02118bd4[]; /* the object */
extern u8 data_02118bdc[]; /* destructor list node */
void func_0206131c(void *self); /* constructor */
void func_02061324(void *self); /* destructor */
void func_020ea304(void *obj, void (*dtor)(void *), void *node);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ec14c(void)
{
    func_0206131c(data_02118bd4);
    func_020ea304(data_02118bd4, func_02061324, data_02118bdc);
}
#pragma thumb reset
#pragma section init end
