#include <nitro/types.h>

extern s32 data_0211bf48;
extern s32 data_0210afd4[];
extern u8 data_0210afd8[];
extern u8 data_0211bf4c[];
extern u8 data_0210afe0[];
extern u8 data_0210aff0[];
void func_0206c1e8(s32 a, s32 b);
void func_0206c784(void *self);
void func_0206caa0(void *self);
void func_0206d040(void *self);
void func_020ea304(void *obj, void (*dtor)(void *), void *node);

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ec210(void)
{
    void *obj;

    data_0211bf48 = 0;
    obj = data_0210afd8;
    data_0210afd4[2] = 0;
    data_0210afd4[1] = 0;
    func_0206c1e8(0, 0);
    func_020ea304(obj, func_0206c784, data_0211bf4c);
    func_0206caa0(data_0210afe0);
    func_0206d040(data_0210aff0);
}
#pragma thumb reset
#pragma section init end
