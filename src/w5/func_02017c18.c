#include <w5/param.h>
extern UnkHash data_021149d0[];

#pragma thumb on
void func_02017c18(UnkStruct_Param *p, UnkHash h, u16 v) {
    if (h.v == data_021149d0[4].v) {
        p->h50 = v;
    } else if (h.v == data_021149d0[0].v) {
        p->h5e = v;
    }
}
#pragma thumb reset
