#include <nitro/types.h>

#pragma thumb on

extern void *sBuffer_util_headline;
extern u8 data_0210d810[];
extern void *kFiles_util_headline[];
void *DWCUtilHeap_Alloc(u32 size, int align);
void DWCUtil_LoadGraphic(void *name, void (*load)(void *buf, int offs, u32 size));
void GX_LoadBG1Char(void *buf, int offs, u32 size);
void GX_LoadBG1Scr(void *buf, int offs, u32 size);
int DWCUtil_GetStartMenu(void);

void DWCUtilHeadline_Init(void) {
    sBuffer_util_headline = DWCUtilHeap_Alloc(0xc0, 4);
    DWCUtil_LoadGraphic(data_0210d810, GX_LoadBG1Char);
    switch (DWCUtil_GetStartMenu()) {
    case 0:
        DWCUtil_LoadGraphic(kFiles_util_headline[0], GX_LoadBG1Scr);
        break;
    case 1:
        DWCUtil_LoadGraphic(kFiles_util_headline[1], GX_LoadBG1Scr);
        break;
    }
}

#pragma thumb reset
