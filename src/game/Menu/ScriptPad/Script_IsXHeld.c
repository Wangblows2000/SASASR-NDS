#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct { s32 f[8]; } UnkG_020548c8;
extern UnkG_020548c8 *gPad;
extern void *gDebugMenu;
BOOL DebugMenu_IsOpen(void *p);
void DebugMenu_IsPadEnabled(void *p, s32 v);
void ScriptVariant_SetInt(void *p, s32 v);

static inline BOOL Check_020548c8(void) {
    UnkG_020548c8 *g = gPad;
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[6] != 0) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsXHeld(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_020548c8()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset
