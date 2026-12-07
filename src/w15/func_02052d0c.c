#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

extern u8 *data_027e0064;
typedef struct { u8 pad[0x10]; u8 b10; u8 pad2[7]; } UnkStruct_02052d0c;
void func_0206c650(void *p, s32 v);

void func_02052d0c(s32 p0, UnkStruct_w15arg *p1) {
    u8 idx = p1->val[0];
    if (((UnkStruct_02052d0c *)data_027e0064)[idx].b10) {
        func_0206c650(p1->f14, 1);
    } else {
        func_0206c650(p1->f14, 0);
    }
}

#pragma thumb reset
