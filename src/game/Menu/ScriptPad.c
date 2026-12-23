#include <nitro/types.h>
#include "game/Menu/ScriptPad.h"
#include "engine/Core/DebugMenu.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Input/Pad.h"
#include "engine/Input/Rumble.h"
#include "engine/Script/ScriptVm.h"
#include "game/Main/MainLoop.h"
#include "game/Race/GameMode.h"

typedef struct UnkG_020545f8 UnkG_020545f8;
typedef struct UnkG_02054648 UnkG_02054648;
typedef struct UnkG_02054698 UnkG_02054698;
typedef struct UnkG_020546e8 UnkG_020546e8;
typedef struct UnkG_02054738 UnkG_02054738;
typedef struct UnkG_02054788 UnkG_02054788;
typedef struct UnkG_020547d8 UnkG_020547d8;
typedef struct UnkG_02054828 UnkG_02054828;
typedef struct UnkG_02054878 UnkG_02054878;
typedef struct UnkG_020548c8 UnkG_020548c8;
typedef struct UnkG_02054918 UnkG_02054918;
typedef struct UnkG_02054968 UnkG_02054968;
typedef struct UnkG_020549b8 UnkG_020549b8;
typedef struct UnkG_02054a08 UnkG_02054a08;
typedef struct UnkG_02054a58 UnkG_02054a58;
typedef struct UnkG_02054aa8 UnkG_02054aa8;
typedef struct UnkG_02054b10 UnkG_02054b10;
typedef struct UnkG_02054b78 UnkG_02054b78;
typedef struct UnkG_02054be0 UnkG_02054be0;
typedef struct UnkG_02054c48 UnkG_02054c48;
typedef struct UnkG_02054c98 UnkG_02054c98;
typedef struct UnkG_02054d14 UnkG_02054d14;
typedef struct UnkG_02054d64 UnkG_02054d64;
typedef struct UnkG_02054e08 UnkG_02054e08;
typedef struct UnkG_02054e40 UnkG_02054e40;

struct UnkG_02054e08 { s32 f[19]; u8 b4c; };

struct UnkG_02054e40 { s32 f[19]; u8 b4c; };

struct UnkG_02054968 { s32 f[8]; };

struct UnkG_020546e8 { s32 f[8]; };

struct UnkG_020549b8 { s32 f[8]; };

struct UnkG_02054738 { s32 f[8]; };

struct UnkG_02054d14 { s32 f[8]; };

struct UnkG_02054c98 { s32 f[8]; };

struct UnkG_02054b10 { u32 f[16]; };

struct UnkG_02054a58 { s32 f[8]; };

struct UnkG_020547d8 { s32 f[8]; };

struct UnkG_02054b78 { u32 f[16]; };

struct UnkG_02054a08 { s32 f[8]; };

struct UnkG_02054788 { s32 f[8]; };

struct UnkG_02054be0 { u32 f[16]; };

struct UnkG_02054878 { s32 f[8]; };

struct UnkG_020545f8 { s32 f[8]; };

struct UnkG_02054828 { s32 f[8]; };

struct UnkG_02054c48 { s32 f[8]; };

struct UnkG_02054d64 { s32 f[19]; u8 b4c; };

struct UnkG_02054aa8 { u32 f[16]; };

struct UnkG_020548c8 { s32 f[8]; };

struct UnkG_02054648 { s32 f[8]; };

struct UnkG_02054918 { s32 f[8]; };

struct UnkG_02054698 { s32 f[8]; };

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_020545a8(void) {
    Pad *g = gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->start == 1) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsStartPressed(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_020545a8()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_020545f8(void) {
    UnkG_020545f8 *g = (UnkG_020545f8 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[5] == 1) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsSelectPressed(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_020545f8()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054648(void) {
    UnkG_02054648 *g = (UnkG_02054648 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[6] == 1) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsXPressed(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054648()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054698(void) {
    UnkG_02054698 *g = (UnkG_02054698 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[7] == 1) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsYPressed(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054698()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_020546e8(void) {
    UnkG_020546e8 *g = (UnkG_020546e8 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[0] == 1) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsAPressed(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_020546e8()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054738(void) {
    UnkG_02054738 *g = (UnkG_02054738 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[1] == 1) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsBPressed(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054738()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054788(void) {
    UnkG_02054788 *g = (UnkG_02054788 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[2] == 1) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsRPressed(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054788()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_020547d8(void) {
    UnkG_020547d8 *g = (UnkG_020547d8 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[3] == 1) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsLPressed(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_020547d8()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054828(void) {
    UnkG_02054828 *g = (UnkG_02054828 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[4] != 0) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsStartHeld(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054828()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054878(void) {
    UnkG_02054878 *g = (UnkG_02054878 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[5] != 0) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsSelectHeld(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054878()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_020548c8(void) {
    UnkG_020548c8 *g = (UnkG_020548c8 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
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

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054918(void) {
    UnkG_02054918 *g = (UnkG_02054918 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[7] != 0) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsYHeld(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054918()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054968(void) {
    UnkG_02054968 *g = (UnkG_02054968 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[0] != 0) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsAHeld(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054968()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_020549b8(void) {
    UnkG_020549b8 *g = (UnkG_020549b8 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[1] != 0) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsBHeld(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_020549b8()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054a08(void) {
    UnkG_02054a08 *g = (UnkG_02054a08 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[2] != 0) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsRHeld(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054a08()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054a58(void) {
    UnkG_02054a58 *g = (UnkG_02054a58 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[3] != 0) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsLHeld(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054a58()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054aa8(void) {
    UnkG_02054aa8 *g = (UnkG_02054aa8 *)gPad;
    BOOL ret = FALSE;
    u32 v;
    BOOL r;
    BOOL b;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    v = g->f[11];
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

void Script_IsUpRepeated(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054aa8()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054b10(void) {
    UnkG_02054b10 *g = (UnkG_02054b10 *)gPad;
    BOOL ret = FALSE;
    u32 v;
    BOOL r;
    BOOL b;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    v = g->f[12];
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

void Script_IsDownRepeated(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054b10()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054b78(void) {
    UnkG_02054b78 *g = (UnkG_02054b78 *)gPad;
    BOOL ret = FALSE;
    u32 v;
    BOOL r;
    BOOL b;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    v = g->f[9];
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

void Script_IsLeftRepeated(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054b78()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054be0(void) {
    UnkG_02054be0 *g = (UnkG_02054be0 *)gPad;
    BOOL ret = FALSE;
    u32 v;
    BOOL r;
    BOOL b;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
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

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054c48(void) {
    UnkG_02054c48 *g = (UnkG_02054c48 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[4] == 1) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsStartPressedKeyboard(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054c48()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL CheckA_02054c98(void) {
    UnkG_02054c98 *g = (UnkG_02054c98 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[0] == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL CheckB_02054c98(void) {
    UnkG_02054c98 *g = (UnkG_02054c98 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f[4] == 1) {
        return TRUE;
    }
    return FALSE;
}

void Script_IsConfirmPressed(s32 p0, UnkStruct_w15arg *p1) {
    if (CheckA_02054c98() || CheckB_02054c98()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054d14(void) {
    UnkG_02054d14 *g = (UnkG_02054d14 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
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

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054d64(void) {
    UnkG_02054d64 *g = (UnkG_02054d64 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    return g->f[16] >= 0 && g->f[15] >= 0;
}

void Script_IsTouching(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054d64()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02054dbc(void) {
    Pad *g = gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return FALSE;
    }
    return g->touchJustPressed;
}

void Script_IsJustTouched(s32 p0, UnkStruct_w15arg *p1) {
    if (Check_02054dbc()) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline s32 Check_02054e08(void) {
    UnkG_02054e08 *g = (UnkG_02054e08 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return -1;
    }
    return g->f[15];
}

void Script_GetTouchX(s32 p0, UnkStruct_w15arg *p1) {
    ScriptVariant_SetInt(p1->f14, Check_02054e08());
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline s32 Check_02054e40(void) {
    UnkG_02054e40 *g = (UnkG_02054e40 *)gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((void *)gDebugMenu)) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((void *)gDebugMenu, 0);
    } else {
        return -1;
    }
    return g->f[16];
}

void Script_GetTouchY(s32 p0, UnkStruct_w15arg *p1) {
    ScriptVariant_SetInt(p1->f14, Check_02054e40());
}

void Script_IsRumblePakPresent(s32 p0, s32 p1) {
    s32 t0 = Rumble_IsPakPresent();
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void Script_PlayRumbleTest(void) {
    s32 t0 = *(u32 *)((u8 *)&gGameData);
    s32 v1 = 0;
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x11c) == 0) {
        *(u8 *)((u8 *)t0 + 0x11c) = 1;
        v1 = 1;
    }
    Rumble_PlayLightHit();
    if (v1 != 0) {
        *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0x11c) = 0;
    }
}

#pragma thumb reset

