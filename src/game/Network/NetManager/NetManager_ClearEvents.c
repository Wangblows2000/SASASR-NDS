// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef void (*UnkCb_02043124)(void *, void *);

extern "C" {
void *NetEventQueue_Peek(void *q);
void NetEventQueue_Remove(void *q, void *m);
}

struct UnkStruct_02043124 {
    u8 pad[0x30];
    u8 q[8];
    inline void flush(void *ctx, UnkCb_02043124 cb)
    {
        void *m;
        while ((m = NetEventQueue_Peek(q)) != 0) {
            if (cb != 0) {
                cb(ctx, m);
            }
            NetEventQueue_Remove(q, m);
        }
    }
};

extern "C" void NetManager_ClearEvents(UnkStruct_02043124 *o)
{
    o->flush(0, 0);
}

#pragma thumb reset
