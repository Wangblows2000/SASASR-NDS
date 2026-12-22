#include <nitro/types.h>

extern u8 data_02118c0c[]; /* the object */
extern u8 data_02118c00[]; /* destructor list node */
void func_02064848(void *self); /* constructor */
void func_02064868(void *self); /* destructor */
void func_020ea304(void *obj, void (*dtor)(void *), void *node);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ec194(void)
{
    func_02064848(data_02118c0c);
    func_020ea304(data_02118c0c, func_02064868, data_02118c00);
}
#pragma thumb reset
#pragma section init end
