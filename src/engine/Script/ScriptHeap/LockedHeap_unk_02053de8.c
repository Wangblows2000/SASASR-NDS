// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w15/sglcpp.h"

#pragma thumb on

extern "C" {
void OS_LockMutex(void *m);
void OS_UnlockMutex(void *m);
s32 BlockHeap_unk_0205e670(UnkSglSub_w15 *s, s32 a, s32 b);

s32 LockedHeap_unk_02053de8(UnkSglCpp_w15 *p, s32 a, s32 b) {
    s32 r;
    OS_LockMutex(p->f24);
    if (!p->b4) {
        p->v13();
    }
    r = BlockHeap_unk_0205e670(&p->sub, a, b);
    OS_UnlockMutex(p->f24);
    return r;
}
}

#pragma thumb reset
