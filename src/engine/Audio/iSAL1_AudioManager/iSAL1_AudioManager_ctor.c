#include <nitro/types.h>

typedef struct {
    void *vt;
    u8 pad4[0x2c];
    s32 v[5][4];     /* 0x30 */
    u8 pad80[0x18];
    s32 a[12];       /* 0x98 */
    u8 padc8[0x5c];
    s32 f124;
} UnkStruct_02057194;

extern u8 iSAL1_AudioManager_vtable[];
void iSAL1_Item_ctorName(UnkStruct_02057194 *o);
void iSAL1_AudioManager_InitLists(UnkStruct_02057194 *o);

#pragma thumb on
UnkStruct_02057194 *iSAL1_AudioManager_ctor(UnkStruct_02057194 *o) {
    iSAL1_Item_ctorName(o);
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
    iSAL1_AudioManager_InitLists(o);
    return o;
}
#pragma thumb reset
