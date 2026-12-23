#include <nitro/types.h>

typedef struct { u32 a, b; } UnkTmp_02037110;

typedef struct {
    u32 data[14];
    u8 f38;
    u8 f39;
    u8 f3a;
} UnkStruct_02037110;

void TP_Init(void);
BOOL TP_GetUserInfo(UnkTmp_02037110 *);
void TP_SetCalibrateParam(UnkTmp_02037110 *);

#pragma thumb on
BOOL Pad_EnableTouch(UnkStruct_02037110 *o)
{
    UnkTmp_02037110 t;
    if (o->f38 != 0) {
        return TRUE;
    }
    if (o->f3a == 0) {
        return FALSE;
    }
    if (o->f39 != 0) {
        o->f38 = TRUE;
        return TRUE;
    }
    TP_Init();
    if (!TP_GetUserInfo(&t)) {
        o->f3a = FALSE;
        return FALSE;
    }
    TP_SetCalibrateParam(&t);
    o->f38 = TRUE;
    return TRUE;
}
#pragma thumb reset
