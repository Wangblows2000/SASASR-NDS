#include <nitro/types.h>
#include <w55/wlerr.h>

#pragma thumb on

void func_02045d74(void);
u32 func_020deb58(u32 a, void (*cb)(void), s32 b);
void func_02043608(UnkStruct_wlchild *p, s32 a);
void func_02040544(u32 a);

BOOL func_02045c98(UnkStruct_wlchild *p) {
    u32 r;
    p->f3f12 = 0;
    p->f3f13 = 0;
    p->f10 = 2;
    r = func_020deb58(p->f31ac, func_02045d74, 2);
    if (r != 2) {
        LatchError(p, r);
        p->f10 = 1;
        func_02040444(p->fc, 0);
        return FALSE;
    }
    func_02043608(p, 1);
    if (p->f31a8) {
        p->f10 = 1;
        func_02040444(p->fc, 0);
        return FALSE;
    }
    if (p->f3190) {
        func_02040544(p->f3190);
    }
    p->f3f16 = 1;
    return TRUE;
}

#pragma thumb reset
