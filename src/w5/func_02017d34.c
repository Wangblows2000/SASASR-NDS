#include <w5/param.h>
extern UnkHash data_02104480[];

#pragma thumb on
void func_02017d34(UnkStruct_Param *p, UnkHash h, u32 v) {
    if (h.v == data_02104480[3].v) {
        p->f54 = v;
    } else if (h.v == data_02104480[2].v) {
        p->f58 = v;
    }
}
#pragma thumb reset
