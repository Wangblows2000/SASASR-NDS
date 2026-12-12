#include <nitro/types.h>
#include "w63/blk.h"

#pragma thumb on

void *func_0208d638(u32 size, u32 align);
void *func_0208cb28(u32 a, void *p, u32 b);
void *func_0208dc9c(void);
u32 func_0208de38(s32 i, u32 v);
void func_0208dd1c(void *l, UnkNode_02120390 *n);
void func_0208dd10(void *l, UnkNode_02120390 *n);

void func_0208c5e0(void) {
    s32 i;
    data_02120390 = func_0208d638(0x450, 4);
    for (i = 0; i < 2; i++) {
        data_02120390[i].f224 = func_0208cb28(0x20, data_02120390[i].heap, 0x10);
        data_02120390[i].f220 = func_0208dc9c();
        data_02120390[i].head.addr = func_0208de38(i, 0x40);
        data_02120390[i].tail.addr = func_0208de38(i, 0x7f) + 8;
        func_0208dd1c(data_02120390[i].f220, &data_02120390[i].head);
        func_0208dd10(data_02120390[i].f220, &data_02120390[i].tail);
    }
}

#pragma thumb reset
