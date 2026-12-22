#include <nitro/types.h>

extern u8 data_02118c6c[]; /* the object */
extern u8 data_02118c74[]; /* destructor list node */
void func_020672b0(void *self); /* constructor */
void func_020672e8(void *self); /* destructor */
void func_020ea304(void *obj, void (*dtor)(void *), void *node);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ec1dc(void)
{
    func_020672b0(data_02118c6c);
    func_020ea304(data_02118c6c, func_020672e8, data_02118c74);
}
#pragma thumb reset
#pragma section init end
