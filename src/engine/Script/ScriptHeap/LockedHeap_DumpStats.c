// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w15/sglcpp.h"

#pragma thumb on

extern "C" {
void OS_LockMutex(void *m);
void BlockHeap_Dump(UnkSglSub_w15 *s);

void LockedHeap_DumpStats(UnkSglCpp_w15 *p) {
    OS_LockMutex(p->f24);
    if (!p->b4) {
        p->v13();
    }
    BlockHeap_Dump(&p->sub);
}
}

#pragma thumb reset
