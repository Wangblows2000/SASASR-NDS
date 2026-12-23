#include <nitro/types.h>
#include "engine/Audio/iSAL1_AudioManager.h"
#include "engine/Audio/iSAL1_Item.h"

#pragma thumb on
UnkStruct_02057194 *iSAL1_AudioManager_ctor(UnkStruct_02057194 *o, s32 name) {
    ((void (*)(UnkStruct_02057194 *, s32))iSAL1_Item_ctorName)(o, name);
    o->vt = iSAL1_AudioManager_vtable;
    o->a[0] = 0; o->a[1] = 0; o->a[2] = 0; o->a[3] = 0;
    o->a[4] = 0; o->a[5] = 0; o->a[6] = 0; o->a[7] = 0;
    o->a[8] = 0; o->a[9] = 0; o->a[10] = 0; o->a[11] = 0;
    o->v[0][0] = 0; o->v[0][2] = 0; o->v[0][1] = 0; o->v[0][3] = 0;
    o->v[1][0] = 0; o->v[1][2] = 0; o->v[1][1] = 0; o->v[1][3] = 0;
    o->v[2][0] = 0; o->v[2][2] = 0; o->v[2][1] = 0; o->v[2][3] = 0;
    o->v[3][0] = 0; o->v[3][2] = 0; o->v[3][1] = 0; o->v[3][3] = 0;
    o->v[4][0] = 0; o->v[4][2] = 0; o->v[4][1] = 0; o->v[4][3] = 0;
    o->f124 = 0;
    iSAL1_AudioManager_InitLists((iSAL1_AudioManager *)o);
    return o;
}
#pragma thumb reset
