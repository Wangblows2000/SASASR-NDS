#include <w5/save.h>

#pragma thumb on
BOOL GameData_SaveGhost(UnkStruct_Save *p) {
    BOOL r;
    if (p->flag == 0) {
        r = SaveCard_BeginSave(gSaveCard, p->slots2[p->cur2]);
        if (r) {
            while (SaveCard_UpdateSave(gSaveCard)) {}
        }
        return r;
    }
    return FALSE;
}
#pragma thumb reset
