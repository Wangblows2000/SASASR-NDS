#include <nitro/types.h>
#include "w15/arg.h"

#pragma thumb on

typedef struct { u32 f[16]; } UnkG_02054be0;
extern UnkG_02054be0 *gPad;
extern void *gDebugMenu;
BOOL DebugMenu_IsOpen(void *p);
void DebugMenu_IsPadEnabled(void *p, s32 v);
void ScriptVariant_SetInt(void *p, s32 v);

static inline BOOL Check_02054be0(void) {
    UnkG_02054be0 *g = gPad;
    BOOL ret = FALSE;
    u32 v;
    BOOL r;
    BOOL b;
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
    } else {
        return FALSE;
    }
    v = g->f[10];
    r = TRUE;
    b = TRUE;
    if (v != 1 && v != 16) b = ret;
    if (!b) {
        if (v <= 16 || ((v - 16) & 3) != 0) {
            r = FALSE;
        }
    }
    return r;
}

void Script_IsRightRepeated(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054be0()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset
