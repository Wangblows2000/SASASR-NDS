#include <nitro/types.h>
#pragma thumb on
typedef struct { u16 count; u16 pad2; u32 offset; } UnkEnt_0208ca74;
extern UnkEnt_0208ca74 *sBanks_util_cell[];
extern void MIi_CpuClear32(u16 v, void *dst, u32 size);
extern void MIi_CpuCopy16(const void *src, void *dst, u32 size);
extern void MIi_CpuCopy32(const void *src, void *dst, u32 size);
void DWCUtilCell_CopyToOam(s32 set, s32 idx, u8 *dst) {
    u8 buf[8];
    UnkEnt_0208ca74 *bank = sBanks_util_cell[set];
    u8 *src = (u8 *)bank + bank[idx].offset;
    s32 count = bank[idx].count;
    s32 i;
    MIi_CpuClear32(0, buf, 8);
    for (i = 0; i < count; i++, src += 6, dst += 8) {
        MIi_CpuCopy16(src, buf, 6);
        MIi_CpuCopy32(buf, dst, 8);
    }
}
#pragma thumb reset
