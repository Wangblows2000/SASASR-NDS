#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 count;
    u16 pad2;
    u32 offset;
} UnkEnt_0208cadc;

extern UnkEnt_0208cadc *sBanks_util_cell[];
extern void *DWCUtilObj_Create(s32 set, u16 count, s32 a2);
extern void *DWCUtilObj_GetOam(void *obj, s32 idx);
extern void DWCUtilCell_CopyToOam(s32 set, s32 idx, void *dst);

void *DWCUtilCell_CreateObj(s32 set, s32 idx, s32 a2) {
    void *obj = DWCUtilObj_Create(set, sBanks_util_cell[set][idx].count, a2);
    DWCUtilCell_CopyToOam(set, idx, DWCUtilObj_GetOam(obj, 0));
    return obj;
}

#pragma thumb reset
