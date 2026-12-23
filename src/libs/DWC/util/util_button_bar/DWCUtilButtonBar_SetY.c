#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *obj[2];   /* 0x00 */
    void *x8;       /* 0x08 */
    void *xc;       /* 0x0c */
    void *x10;      /* 0x10 */
    u16 x14;
    s8 x16;
    u8 x17;
} UnkStruct_02120228;
typedef struct { u16 x0; u16 x2; } UnkStruct_020fd47c;

extern UnkStruct_02120228 *sWork_util_button_bar;
extern u8 kDWCUtilButtonCounts[];
extern u8 kDWCUtilButtonSlots[][2];
extern UnkStruct_020fd47c kDWCUtilButtonPositions[];
void DWCUtilObj_SetPosition(void *obj, int a, int b, int y);

void DWCUtilButtonBar_SetY(int y) {
    int n = kDWCUtilButtonCounts[sWork_util_button_bar->x17];
    int i;
    DWCUtilObj_SetPosition(sWork_util_button_bar->x8, -1, 0, y);
    for (i = 0; i < n; i++) {
        DWCUtilObj_SetPosition(sWork_util_button_bar->obj[i], -1, kDWCUtilButtonPositions[kDWCUtilButtonSlots[sWork_util_button_bar->x17][i]].x0, y + 4);
    }
}

#pragma thumb reset
