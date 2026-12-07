#include <w5/param.h>
void func_0200ef1c(UnkStruct_Param *p);

#pragma thumb on
void func_02017bec(UnkStruct_Param *p) {
    func_0200ef1c(p);
    p->h50 = 0x7c1f;
    p->h5e = 0x7c1f;
    p->f54 = 0x7d00;
    p->f58 = 4;
    p->b5c = 1;
}
#pragma thumb reset
