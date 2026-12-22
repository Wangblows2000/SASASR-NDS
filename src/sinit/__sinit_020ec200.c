#include <nitro/types.h>

extern u8 data_02118c80[];
void func_02065cc0(void *self);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ec200(void)
{
    func_02065cc0(data_02118c80);
}
#pragma thumb reset
#pragma section init end
