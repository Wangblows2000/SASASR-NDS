#include <nitro/types.h>
#include "w63/blk2.h"

#pragma thumb on

void *func_0208d638(u32 size, u32 align);
void *func_0208cb28(u32 a, void *p, u32 b);
void *func_0208dc9c(void);
void func_0208dd1c(void *l, UnkNode_021203cc *n);
void func_0208dd10(void *l, UnkNode_021203cc *n);

void func_0208de4c(void) {
    s32 i;
    data_021203cc = func_0208d638(0x340, 4);
    for (i = 0; i < 2; i++) {
        data_021203cc[i].f19c = func_0208cb28(0x20, data_021203cc[i].heap, 0xc);
        data_021203cc[i].f198 = func_0208dc9c();
        data_021203cc[i].head.pos = 0x300;
        data_021203cc[i].tail.pos = 0x400;
        func_0208dd1c(data_021203cc[i].f198, &data_021203cc[i].head);
        func_0208dd10(data_021203cc[i].f198, &data_021203cc[i].tail);
    }
}

#pragma thumb reset
