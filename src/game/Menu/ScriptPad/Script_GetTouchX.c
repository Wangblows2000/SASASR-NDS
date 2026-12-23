#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct { s32 f[19]; u8 b4c; } UnkG_02054e08;
extern UnkG_02054e08 *gPad;
extern void *gDebugMenu;
BOOL DebugMenu_IsOpen(void *p);
void DebugMenu_IsPadEnabled(void *p, s32 v);
void ScriptVariant_SetInt(void *p, s32 v);

static inline s32 Check_02054e08(void) {
    UnkG_02054e08 *g = gPad;
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
    } else {
        return -1;
    }
    return g->f[15];
}

void Script_GetTouchX(s32 p0, UnkStruct_w15arg *p1) {
    ScriptVariant_SetInt(p1->f14, Check_02054e08());
}

#pragma thumb reset
