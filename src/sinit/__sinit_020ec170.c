#include <nitro/types.h>

extern u8 data_02118bec[]; /* the object */
extern u8 data_02118bf4[]; /* destructor list node */
void func_02063c10(void *self); /* constructor */
void func_02063c18(void *self); /* destructor */
void func_020ea304(void *obj, void (*dtor)(void *), void *node);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ec170(void)
{
    func_02063c10(data_02118bec);
    func_020ea304(data_02118bec, func_02063c18, data_02118bf4);
}
#pragma thumb reset
#pragma section init end
