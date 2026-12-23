#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x3270];
    void *f3270;
} UnkStruct_02044288;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 s);
s32 DWC_CheckDirtyFlag(void *p);
void DWC_ClearDirtyFlag(void *p);

BOOL WfcLink_ConsumeUserDataDirty(UnkStruct_02044288 *o)
{
    u32 s = OS_DisableInterrupts();
    BOOL r = DWC_CheckDirtyFlag(o->f3270) != 0 ? TRUE : FALSE;
    if (r) {
        DWC_ClearDirtyFlag(o->f3270);
    }
    OS_RestoreInterrupts(s);
    return r;
}

#pragma thumb reset
