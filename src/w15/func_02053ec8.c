#include <nitro/types.h>
#include "w15/sgl.h"

#pragma thumb on

void func_020d72bc(void *m);
void func_020d72f8(void *m);
BOOL func_0205e95c(UnkSglSub_w15 *s, s32 a, s32 b);

BOOL func_02053ec8(UnkSgl_w15 *p, s32 a, s32 b) {
    void *m = p->f24;
    func_020d72bc(m);
    if (func_0205e95c(&p->sub, a, b)) {
        func_020d72f8(m);
        return TRUE;
    }
    func_020d72f8(m);
    return FALSE;
}

#pragma thumb reset
