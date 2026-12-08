#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

u32 *func_02091aa0(void *id, s32 b);
void func_020ad6f4(u32 p);
void func_020998d8(void *id);

BOOL func_02097260(void *id) {
    u32 *p;
    BOOL r;
    func_020996c0()->unk680 = id;
    p = func_02091aa0(id, 0);
    if (p != NULL) {
        W32Obj *o = func_020996c0();
        r = TRUE;
        o->unk629 = r;
        func_020ad6f4(*p);
        func_020996c0()->unk629 = 0;
        func_020998d8(id);
    } else {
        func_020998d8(id);
        r = FALSE;
    }
    return r;
}

#pragma thumb reset
