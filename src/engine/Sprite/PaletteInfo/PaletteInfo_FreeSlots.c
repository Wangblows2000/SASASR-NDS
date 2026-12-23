#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    s32 f4;
} UnkRes_0203fd70;

typedef struct {
    u8 pad0[0x10];
    UnkRes_0203fd70 *f10;
    u8 pad14[0x3c];
    u32 f50;
    s32 f54;
    u32 f58;
    u32 f5c;
} UnkStruct_0203fd70;

extern u32 sFreeBgPalettesMain;
extern u32 sFreeObjPalettesSub;
extern u32 sFreeObjPalettesMain;
extern u32 sFreeBgPalettesSub;

void PaletteSlots_Free(u32 *, u32);

void PaletteInfo_FreeSlots(UnkStruct_0203fd70 *p) {
    u32 *m = NULL;
    if (p->f10->f4 == 0) {
        if (p->f54 == 1) {
            switch (p->f50 & 3) {
            case 1:
                m = &sFreeObjPalettesMain;
                break;
            case 2:
                m = &sFreeObjPalettesSub;
                break;
            case 3:
                m = &sFreeObjPalettesMain;
                break;
            }
        }
        if (p->f54 == 2) {
            switch (p->f50 & 3) {
            case 1:
                m = &sFreeBgPalettesMain;
                break;
            case 2:
                m = &sFreeBgPalettesSub;
                break;
            case 3:
                m = &sFreeBgPalettesMain;
                break;
            }
        }
    }
    if (p->f58 & 1) {
        *(vu16 *)0x05000000 = 0;
    }
    if (p->f5c & 1) {
        *(vu16 *)0x05000000 = 0;
    }
    if (p->f58 != 0) {
        PaletteSlots_Free(m, p->f58);
    }
    if (p->f5c != 0) {
        PaletteSlots_Free(m, p->f5c);
    }
}

#pragma thumb reset
