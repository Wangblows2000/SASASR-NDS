#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x28];
    void *f28;          /* 0x28 */
    u32 f2c;            /* 0x2c */
} UnkObj_0208d098;

typedef struct {
    u8 pad0[0x610];
    UnkObj_0208d098 obj;    /* 0x610 */
} UnkStruct_021203a0;

extern UnkStruct_021203a0 *sWork_util_text;
extern void DWCUtilTask_Delete(s32 a, u32 b);
extern void *G2_GetBG0CharPtr(void);
extern void MIi_CpuClear16(u32 v, void *dst, u32 size);
extern void DWCUtilHeap_FreeAndClear(void *p);

void DWCUtilText_DestroyBgCanvas(UnkObj_0208d098 *o) {
    DWCUtilTask_Delete(1, o->f2c);
    if (o == &sWork_util_text->obj) {
        MIi_CpuClear16(0, G2_GetBG0CharPtr(), 0x6000);
    } else {
        MIi_CpuClear16(0, G2_GetBG0CharPtr(), 0x3000);
    }
    DWCUtilHeap_FreeAndClear(&o->f28);
}

#pragma thumb reset
