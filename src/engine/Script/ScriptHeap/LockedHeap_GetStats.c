// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w15/sglcpp.h"

#pragma thumb on

extern "C" {
void OS_LockMutex(void *m);
void OS_UnlockMutex(void *m);

void LockedHeap_GetStats(UnkSglCpp_w15 *p, s32 a) {
    OS_LockMutex(p->f24);
    ((UnkSglSubCpp_w15 *)&p->sub)->v0(a);
    OS_UnlockMutex(p->f24);
}
}

#pragma thumb reset
