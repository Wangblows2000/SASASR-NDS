#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct { s32 f[8]; } UnkG_02054d14;
extern UnkG_02054d14 *gPad;
extern void *gDebugMenu;
BOOL DebugMenu_IsOpen(void *p);
void DebugMenu_IsPadEnabled(void *p, s32 v);
void ScriptVariant_SetInt(void *p, s32 v);

static inline BOOL Check_02054d14(void) {
    UnkG_02054d14 *g = gPad;
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[1] == 1) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsBackPressed(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054d14()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset
