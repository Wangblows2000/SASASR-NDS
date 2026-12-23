#include <nitro/types.h>
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_oam.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

void DWCUtilCell_LoadBank(s32 idx, const char *path) {
    u32 size;
    sBanks_util_cell[idx] = DWCUtilFile_Load(path, &size, 4);
}

void DWCUtilCell_UnloadBank(s32 p0) {
    ((s32 (*)())DWCUtilFile_Unload)(*(u32 *)((u8 *)sBanks_util_cell + ((s32)p0 << 2)));
    *(u32 *)((u8 *)sBanks_util_cell + ((s32)p0 << 2)) = 0;
}

void DWCUtilCell_CopyToOam(s32 set, s32 idx, u8 *dst) {
    u8 buf[8];
    DWCUtilCellEntry *bank = sBanks_util_cell[set];
    u8 *src = (u8 *)bank + bank[idx].offset;
    s32 count = bank[idx].oamCount;
    s32 i;
    MIi_CpuClear32(0, buf, 8);
    for (i = 0; i < count; i++, src += 6, dst += 8) {
        MIi_CpuCopy16(src, buf, 6);
        MIi_CpuCopy32(buf, dst, 8);
    }
}

s32 DWCUtilCell_CreateOam(s32 p0, s32 p1) {
    s32 t0 = ((s32 (*)())DWCUtilOam_Alloc)();
    DWCUtilCell_CopyToOam(p0, p1, (u8 *)t0);
    return t0;
}

void *DWCUtilCell_CreateObj(s32 set, s32 idx, s32 a2) {
    void *obj = ((void * (*)(s32, u16, s32))DWCUtilObj_Create)(set, sBanks_util_cell[set][idx].oamCount, a2);
    DWCUtilCell_CopyToOam(set, idx, (u8 *)DWCUtilObj_GetOam(obj, 0));
    return obj;
}

#pragma thumb reset

