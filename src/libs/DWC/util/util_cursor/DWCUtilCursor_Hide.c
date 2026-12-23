#include <nitro/types.h>

#pragma thumb on

extern void **sSprites_util_cursor;
void DWCUtilObj_Destroy(void *obj);

void DWCUtilCursor_Hide(void) {
    int i;
    for (i = 0; i < 4; i++) {
        if (sSprites_util_cursor[i] != NULL) {
            DWCUtilObj_Destroy(sSprites_util_cursor[i]);
            sSprites_util_cursor[i] = NULL;
        }
    }
}

#pragma thumb reset
