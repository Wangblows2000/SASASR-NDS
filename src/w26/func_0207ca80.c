#include <nitro/types.h>

#pragma thumb on

extern void *data_02120274;
extern u8 data_0210d810[];
extern void *data_0210d7c0[];
void *func_0208d638(u32 size, int align);
void func_0207c7f0(void *name, void (*load)(void *buf, int offs, u32 size));
void func_020cf264(void *buf, int offs, u32 size);
void func_020cf0cc(void *buf, int offs, u32 size);
int func_0207f184(void);

void func_0207ca80(void) {
    data_02120274 = func_0208d638(0xc0, 4);
    func_0207c7f0(data_0210d810, func_020cf264);
    switch (func_0207f184()) {
    case 0:
        func_0207c7f0(data_0210d7c0[0], func_020cf0cc);
        break;
    case 1:
        func_0207c7f0(data_0210d7c0[1], func_020cf0cc);
        break;
    }
}

#pragma thumb reset
