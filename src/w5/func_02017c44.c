#include <w5/param.h>
extern UnkHash data_021149d0[];

#pragma thumb on
void func_02017c44(UnkStruct_Param *p, UnkHash h, u32 v) {
    if (h.v == data_021149d0[3].v) {
        p->f54 = v;
    } else if (h.v == data_021149d0[2].v) {
        p->f58 = v;
    }
}
#pragma thumb reset
