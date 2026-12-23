#include <nitro/types.h>
#include "libs/DWC/util/util_cursor.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_obj.h"

#pragma thumb on

void DWCUtilCursor_Init(void) {
    s32 t0 = ((s32 (*)())DWCUtilHeap_Alloc)(0x10, 4);
    *(u32 *)sSprites_util_cursor = t0;
}

void DWCUtilCursor_Shutdown(void) {
    DWCUtilCursor_Hide();
    DWCUtilHeap_FreeAndClear(sSprites_util_cursor);
}

void DWCUtilCursor_ShowPair(int idx, int x0, int x1, int y) {
    int i;
    DWCUtilCursor_Hide();
    for (i = 0; i < 2; i++) {
        (*(void ** *)sSprites_util_cursor)[i] = DWCUtilCell_CreateObj(0, kPairCells_util_cursor[idx][i], 1);
        DWCUtilObj_SetPriority((*(void ** *)sSprites_util_cursor)[i], -1, 1);
    }
    DWCUtilObj_SetPosition((*(void ** *)sSprites_util_cursor)[0], -1, x0, y);
    DWCUtilObj_SetPosition((*(void ** *)sSprites_util_cursor)[1], -1, x1, y);
}

void DWCUtilCursor_ShowBox(int x0, int x1, int y0, int y1) {
    int i;
    int id = 6;
    DWCUtilCursor_Hide();
    for (i = 0; i < 4; i++) {
        (*(void ** *)sSprites_util_cursor)[i] = DWCUtilCell_CreateObj(0, id, 1);
        DWCUtilObj_SetPriority((*(void ** *)sSprites_util_cursor)[i], -1, 1);
        id++;
    }
    DWCUtilObj_SetPosition((*(void ** *)sSprites_util_cursor)[0], -1, x0, y0);
    DWCUtilObj_SetPosition((*(void ** *)sSprites_util_cursor)[1], -1, x1, y0);
    DWCUtilObj_SetPosition((*(void ** *)sSprites_util_cursor)[2], -1, x0, y1);
    DWCUtilObj_SetPosition((*(void ** *)sSprites_util_cursor)[3], -1, x1, y1);
}

void DWCUtilCursor_Hide(void) {
    int i;
    for (i = 0; i < 4; i++) {
        if ((*(void ** *)sSprites_util_cursor)[i] != NULL) {
            DWCUtilObj_Destroy((*(void ** *)sSprites_util_cursor)[i]);
            (*(void ** *)sSprites_util_cursor)[i] = NULL;
        }
    }
}

#pragma thumb reset

