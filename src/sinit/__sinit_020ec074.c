#include <nitro/types.h>

extern s32 data_0210a3b4[];
extern s32 data_02118b74[];
extern u8 data_02118b9c[];
extern u8 data_02118b90[];
fx32 func_020ce1a4(fx32 a, fx32 b); /* multiply */
fx32 func_020cd8e8(fx32 a, fx32 b); /* divide */
void func_0205e4a0(void *self); /* element constructor */
void func_0205e4a8(void *self); /* destructor of data_02118b9c */
void *func_020ea474(u32 count, u32 size, s32 pad, void (*ctor)(void *), void (*dtor)(void *)); /* new T[count] */
void func_020ea304(void *obj, void (*dtor)(void *), void *node);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ec074(void)
{
    data_0210a3b4[3] = 0x3244; /* pi */
    data_0210a3b4[1] = func_020cd8e8(func_020ce1a4(data_0210a3b4[3], data_0210a3b4[5]), data_0210a3b4[4]);
    data_02118b74[10] = 0;
    data_02118b74[11] = 200;
    data_02118b74[12] = (s32)func_020ea474(data_02118b74[11], 8, 0, func_0205e4a0, 0);
    func_020ea304(data_02118b9c, func_0205e4a8, data_02118b90);
}
#pragma thumb reset
#pragma section init end
