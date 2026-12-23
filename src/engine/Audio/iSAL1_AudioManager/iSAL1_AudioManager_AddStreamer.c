// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"

#pragma thumb on

extern "C" {
extern char data_02109408[];
s32 iSAL1_Item_GetId(void *e);
void Debug_Printf(const char *fmt, ...);

static inline void Add_020583d0(PtrSet_w17 *s, void *e) {
    s32 i;
    if (s->count >= s->cap / 4 * 3) {
        Debug_Printf(data_02109408, s->count + 1, s->cap);
    }
    for (i = 0; i < s->cap; i++) {
        if (s->arr[i] == 0) {
            s->arr[i] = e;
            s->count++;
            break;
        }
    }
}

s32 iSAL1_AudioManager_AddStreamer(UnkObj_w17 *o, void *e) {
    s32 i;
    if (e == 0) {
        return 1;
    }
    o->v29(4);
    o->set[4].cur = -1;
    while (PtrSet_w17_Next(&o->set[4], &o->set[4].cur)) {
        void *x = PtrSet_w17_Get(&o->set[4]);
        if (iSAL1_Item_GetId(x) == iSAL1_Item_GetId(e)) {
            o->v2a(4);
            return 1;
        }
    }
    Add_020583d0(&o->set[4], e);
    o->v2a(4);
    return 0;
}
}

#pragma thumb reset
