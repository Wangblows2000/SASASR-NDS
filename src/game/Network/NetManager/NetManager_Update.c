// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w11/netmgr.h"

#pragma thumb on

extern "C" {

void WfsShare_Update(void *p);
void NetLink_WakeThread(UnkObj_w11 *p);
void NetSession_Update(u8 *p);
BOOL NetLink_IsRunning(UnkObj_w11 *p);
void MultibootParent_dtor(void *p);
void NetHeap_Free(void *heap, void *p);
void NetSession_Reset(u8 *p);

void NetManager_Update(UnkMgr_w11 *o)
{
    if (o->f20 != 0) {
        WfsShare_Update(o->f20);
    }
    if (o->f28 != 0) {
        NetLink_WakeThread(o->f28);
        NetSession_Update(o->f4);
        if (!NetLink_IsRunning(o->f28)) {
            o->f28->v0();
            if (o->f14 != 0) {
                MultibootParent_dtor(o->f14);
                NetHeap_Free(o->f0, o->f10);
            }
            o->f14 = 0;
            o->f10 = 0;
            if (o->f20 != 0) {
                NetHeap_Free(o->f0, o->fc);
            }
            o->f20 = 0;
            o->fc = 0;
            NetHeap_Free(o->f0, o->f8);
            o->f28 = 0;
            o->f24 = 0;
            o->f1c = 0;
            o->f18 = 0;
            o->f14 = 0;
            NetSession_Reset(o->f4);
        }
    }
}

}

#pragma thumb reset
