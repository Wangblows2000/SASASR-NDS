#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xe7];
    u8 fe7;
    u8 pade8[0xf5 - 0xe8];
    u8 ff5;
    u8 ff6;
} UnkStruct_0208897c;

UnkStruct_0208897c *DWCUtilConfig_GetEdited(void);

BOOL DWCUtilSettingList_IsItemEnabled(s32 a) {
    UnkStruct_0208897c *s = DWCUtilConfig_GetEdited();
    BOOL ret = TRUE;
    switch (a) {
    case 7:
        if (s->ff5 == 0) {
            ret = FALSE;
        }
        break;
    case 0:
    case 1:
        if (s->fe7 == 1 || s->fe7 == 2) {
            ret = FALSE;
        }
        break;
    case 2:
    case 3:
    case 8:
        break;
    case 4:
    case 5:
    case 6:
        if (s->ff5 != 0) {
            ret = FALSE;
        }
        break;
    case 9:
    case 10:
        if (s->ff6 != 0) {
            ret = FALSE;
        }
        break;
    }
    return ret;
}

#pragma thumb reset
