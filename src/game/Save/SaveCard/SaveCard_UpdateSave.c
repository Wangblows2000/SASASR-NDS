// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020069b0 {
    u8 unk0[0x20d];
    u8 unk20D;
    u8 unk20E[0x12a];
    u32 unk338;
    u32 unk33C;
    void *unk340;
} UnkStruct_020069b0;

extern u8 gHeapUseTemp;
void Heap_Free(u32 heap, void *p);
void OS_GetTick(void);

BOOL SaveCard_UpdateSave(UnkStruct_020069b0 *self) {
    if (self->unk338 != 0) {
        if (self->unk20D) {
            return TRUE;
        }
        self->unk338 = 0;
        gHeapUseTemp = 1;
        Heap_Free(3, self->unk340);
        gHeapUseTemp = 0;
        self->unk340 = NULL;
        OS_GetTick();
    }
    return FALSE;
}

#pragma thumb reset
