#include <w5/save.h>

#pragma thumb on
BOOL GameData_LoadLicenses(UnkStruct_Save *p) {
    BOOL r;
    if (p->flag == 0) {
        r = SaveCard_BeginLoad(gSaveCard, p->arg);
        if (r) {
            while (SaveCard_UpdateLoad(gSaveCard)) {}
        }
        return r;
    }
    return FALSE;
}
#pragma thumb reset
