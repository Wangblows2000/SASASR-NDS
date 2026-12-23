#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x84];
    u32 f84;
} UnkStruct_0212038c;

typedef struct {
    void *p;
} UnkHandle_0208c580;

extern UnkStruct_0212038c *sWork_util_file;
extern void DWCUtilHeap_FreeAndClear(void *p);
extern void DWCUtilStack_Push(u32 v, void *p);

void DWCUtilFile_Unload(UnkHandle_0208c580 h) {
    DWCUtilHeap_FreeAndClear(&h);
    DWCUtilStack_Push(sWork_util_file->f84, h.p);
}

#pragma thumb reset
