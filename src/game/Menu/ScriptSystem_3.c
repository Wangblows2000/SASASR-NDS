#include <nitro/types.h>
#include "game/Menu/ScriptSystem.h"
#include "engine/Script/ScriptHeap.h"
#include "engine/Script/ScriptVm.h"
#include "game/Menu/ScriptPad.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_SetCreditsMusicEnabled(s32 p0, UnkStruct_w15arg *p1) {
    sCreditsMusicEnabled = p1->val[0] ? TRUE : FALSE;
}

void Script_IsCreditsMusicEnabled(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u8 *)((u8 *)&sCreditsMusicEnabled));
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_CountTextLines(s32 p0, UnkStruct_w15arg *p1) {
    char *s = (char *)p1->val[0];
    s32 n = 1;
    if (*s != 0) {
        do {
            if (*s == '$' && s[1] == 'n') {
                n++;
            }
            s++;
        } while (*s != 0);
    }
    ScriptVariant_SetUlong(p1->f14, n);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_IsHeaderLine(s32 p0, UnkStruct_w15arg *p1) {
    char *s = *(char **)p1->val;
    u32 len;
    if (!s) {
        ScriptVariant_SetInt(p1->f14, FALSE);
    } else if ((len = strlen(s)) < 2) {
        ScriptVariant_SetInt(p1->f14, FALSE);
    } else {
        u32 last = len - 1;
        if (s[len - 2] == '$' && s[last] == 'h') {
            ScriptVariant_SetInt(p1->f14, TRUE);
        } else {
            ScriptVariant_SetInt(p1->f14, FALSE);
        }
    }
}

s32 _ZdlPv();

s32 ScriptString_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)ScriptString_vtable;
    ScriptHeap_Free(*(u32 *)((u8 *)p0 + 0x8));
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    _ZdlPv(p0);
    return (s32)p0;
}

void ScriptString_GetText(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        if (*(u8 *)t0 != 0) {
            OS_SPrintf((void *)(*(u32 *)p1), data_0210904c, t0);
        }
    }
}

#pragma thumb reset

