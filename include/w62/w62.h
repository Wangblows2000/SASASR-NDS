#ifndef W62_H
#define W62_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
} W62Oam;

void *DWCUtilHeap_Alloc(u32 size, s32 align);
void DWCUtilHeap_FreeAndClear(void *p);
void *DWCUtilText_CreateBgCanvas(s32 a, s32 b);
W62Oam *DWCUtilCell_CreateOam(s32 a, s32 b);
void *DWCUtilTask_Add(s32 a, void (*cb)(void), s32 b, s32 c);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);

#ifdef __cplusplus
}
#endif
#endif
