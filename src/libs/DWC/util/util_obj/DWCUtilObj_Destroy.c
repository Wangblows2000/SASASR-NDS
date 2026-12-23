#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x220];
    u32 f220;
    u32 f224;
} UnkStruct_02120390;

typedef struct {
    u8 pad0[8];
    u32 *f8;
    u8 fc;
} UnkObj_0208c7f0;

extern UnkStruct_02120390 *sAllocators_util_obj;
extern void DWCUtilList_Remove(UnkObj_0208c7f0 *o);
extern void DWCUtilStack_Push(u32 v, void *p);

void DWCUtilObj_Destroy(UnkObj_0208c7f0 *o) {
    u32 *e = o->f8;
    s32 idx = 0;
    s32 i;
    for (i = 0; i < o->fc; i++) {
        *e = (*e & 0xc1fffcff) | 0x200;
        e += 2;
    }
    DWCUtilList_Remove(o);
    if ((u8 *)o >= (u8 *)&sAllocators_util_obj[1]) {
        idx = 1;
    }
    DWCUtilStack_Push(sAllocators_util_obj[idx].f224, o);
}

#pragma thumb reset
