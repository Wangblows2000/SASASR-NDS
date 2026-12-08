// bss: 0x0212035c-0x02120360
#include <nitro/types.h>
#define data_0212035c data_0212035c_ext
#include <w29/snd35c.h>
#undef data_0212035c

#pragma thumb on

UnkStruct_0212035c *data_0212035c = 0;
void func_0208e3e0(s32 a, u32 b);
void func_0208c7f0(u32 h);
void func_0208d650(void **p);

void func_0208827c(void) {
    func_0208e3e0(0, data_0212035c->fc);
    func_0208c7f0(data_0212035c->f0);
    func_0208d650((void **)&data_0212035c);
}

#pragma thumb reset
