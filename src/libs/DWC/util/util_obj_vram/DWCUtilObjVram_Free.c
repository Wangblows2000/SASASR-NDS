#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x19c];
    void *queue;    /* 0x19c */
} UnkStruct_021203cc;

extern UnkStruct_021203cc *sAllocators_util_obj_vram;
extern void DWCUtilList_Remove(void *o);
extern void DWCUtilStack_Push(void *q, void *p);

void DWCUtilObjVram_Free(void *o) {
    s32 idx = 0;
    DWCUtilList_Remove(o);
    if ((u8 *)o >= (u8 *)&sAllocators_util_obj_vram[1]) {
        idx = 1;
    }
    DWCUtilStack_Push(sAllocators_util_obj_vram[idx].queue, o);
}

#pragma thumb reset
