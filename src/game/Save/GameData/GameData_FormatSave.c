#include <w5/save.h>

#pragma thumb on
s32 GameData_FormatSave(UnkStruct_Save *p) {
    s32 r = 0;
    u32 i;
    if (p->flag == 0) {
        if (SaveCard_HasError(gSaveCard)) {
            r = -2;
        } else if (!SaveCard_WriteSignatures(gSaveCard)) {
            r = -2;
        } else {
            MI_CpuFill8(p->data10, 0, 0x48);
            SaveCard_BeginSave(gSaveCard, p->arg);
            while (SaveCard_UpdateSave(gSaveCard)) {}
            if (SaveCard_HasError(gSaveCard)) {
                r = -2;
            } else {
                for (i = 0; i < 3 && r >= 0; i++) {
                    SaveCard_BeginSave(gSaveCard, p->slots[i]);
                    while (SaveCard_UpdateSave(gSaveCard)) {}
                    if (SaveCard_HasError(gSaveCard)) r = -2;
                }
            }
        }
    }
    return r;
}
#pragma thumb reset
