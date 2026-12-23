#include <nitro/types.h>

typedef struct {
    s32 f0;
    s32 f4;
} UnkStruct_020372ac;

extern void *gDebugMenu;

BOOL DebugMenu_IsOpen(void *);
void DebugMenu_IsPadEnabled(void *, s32);

#pragma thumb on
BOOL Pad_IsBJustPressed(UnkStruct_020372ac *o)
{
    BOOL r;
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
        r = FALSE;
    } else {
        r = FALSE;
        goto end;
    }
    if (o->f4 == 1) {
        r = TRUE;
    }
end:
    return r;
}
#pragma thumb reset
