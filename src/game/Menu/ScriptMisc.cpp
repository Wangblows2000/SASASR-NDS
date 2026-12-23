// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Menu/ScriptMisc.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Graphics/Ui/UiText.h"
#include "engine/Script/ScriptVm.h"
#include "game/Menu/ScriptPad.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/os/os_reset.h"
#include "libs/Runtime/fp/f_itof.h"

#pragma thumb on

void Script_SeedRandom(s32 p0, u8 *p1) {
    *(u32 *)sScriptRandom = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    *(u32 *)((u8 *)sScriptRandom + 0x4) = 0x5d588b65;
    *(u32 *)((u8 *)sScriptRandom + 0x8) = 0x269ec3;
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline u16 Rand16_02053898(MATHRandContext16 *c, u16 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return c->x >> 16;
    }
    return ((c->x >> 16) * max) >> 16;
}

void Script_GetRandom(s32 p0, UnkStruct_w15arg *p1) {
    u16 lo = p1->val[0];
    u16 hi = p1->val[1];
    ScriptVariant_SetUlong(p1->f14, lo + Rand16_02053898((MATHRandContext16 *)&sScriptRandom, hi - lo));
}

void Script_GetVBlankCount(s32 p0, s32 p1) {
    ((s32 (*)(...))ScriptVariant_SetUlong)(((u8 *)p1 + 0x14), *(u32 *)0x2fffc3c, *(u32 *)0x2fffc3c);
}

struct UnkObj_020538f4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c();
    virtual void v1d(s32 a);   /* 0x74 */
    virtual void v1e(); virtual void v1f(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual void v23();        /* 0x8c */
};

extern "C" {

void Script_PlaceAfterText(s32 p0, UnkStruct_w15arg *p1) {
    s32 *v = p1->val;
    s32 id2 = v[2];
    s32 k1 = v[1];
    s32 k2 = v[3];
    UnkObj_020538f4 *o1 = ((UnkObj_020538f4 * (*)(void *, s32))UiSceneManager_FindObject)(((u8 *)&gUiSceneManager), v[0]);
    u32 x = ((u32 (*)(UnkObj_020538f4 *))UiText_GetLineWidth)(o1);
    s32 base = UiKeyframeTrack_FindKeyframeForEdit((UnkStruct_func_0206289c *)*(void **)((u8 *)o1 + 0xd4), k1)->x;
    UnkObj_020538f4 *o2 = ((UnkObj_020538f4 * (*)(void *, s32))UiSceneManager_FindObject)(((u8 *)&gUiSceneManager), id2);
    UiKeyframe *n2 = UiKeyframeTrack_FindKeyframeForEdit((UnkStruct_func_0206289c *)*(void **)((u8 *)o2 + 0xd4), k2);
    float f;
    s32 i;
    if (x != 0) {
        f = 0.5f + ((float (*)(u32))_ffltu)(x << 12);
    } else {
        f = ((float (*)(u32))_ffltu)(x << 12) - 0.5f;
    }
    i = ((s32 (*)(s32, s32))FX_Div)((s32)f, 1 << 20);
    n2->x = base + (i + ((s32 (*)(s32, s32))FX_Div)(1 << 13, 1 << 20));
    o2->v23();
    o2->v1d(0);
}
}

void UiObject_MarkDirty(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xce) = (0x10 | *(u8 *)((u8 *)p0 + 0xce));
}

struct UnkObj_020539a4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c();
    virtual void v1d(s32 a);   /* 0x74 */
    virtual void v1e(); virtual void v1f(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual void v23();        /* 0x8c */
};

extern "C" {

void Script_PlaceBeforeText(s32 p0, UnkStruct_w15arg *p1) {
    s32 *v = p1->val;
    s32 id2 = v[2];
    s32 id1 = v[0];
    s32 k2 = v[3];
    s32 k1 = v[1];
    u32 y = p1->mode > 4 ? v[4] : 0;
    UnkObj_020539a4 *o1 = ((UnkObj_020539a4 * (*)(void *, s32))UiSceneManager_FindObject)(((u8 *)&gUiSceneManager), id1);
    u32 x = ((u32 (*)(UnkObj_020539a4 *))UiText_GetLineWidth)(o1);
    s32 base = UiKeyframeTrack_FindKeyframeForEdit((UnkStruct_func_0206289c *)*(void **)((u8 *)o1 + 0xd4), k1)->x;
    UnkObj_020539a4 *o2 = ((UnkObj_020539a4 * (*)(void *, s32))UiSceneManager_FindObject)(((u8 *)&gUiSceneManager), id2);
    UiKeyframe *n2 = UiKeyframeTrack_FindKeyframeForEdit((UnkStruct_func_0206289c *)*(void **)((u8 *)o2 + 0xd4), k2);
    float f;
    s32 i;
    if (x != 0) {
        f = 0.5f + ((float (*)(u32))_ffltu)(x << 12);
    } else {
        f = ((float (*)(u32))_ffltu)(x << 12) - 0.5f;
    }
    i = ((s32 (*)(s32, s32))FX_Div)((s32)f, 1 << 20);
    i = i + ((s32 (*)(s32, s32))FX_Div)((u32)(1 << 20) >> 4, 1 << 20);
    if (y != 0) {
        f = 0.5f + ((float (*)(u32))_ffltu)(y << 12);
    } else {
        f = ((float (*)(u32))_ffltu)(y << 12) - 0.5f;
    }
    n2->x = base - i - ((s32 (*)(s32, s32))FX_Div)((s32)f, 1 << 20);
    o2->v23();
    o2->v1d(0);
}
}

void Script_IsPreviewBuild(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

void Script_GetBuildString(s32 p0, u8 *p1) {
    OS_SPrintf((void *)*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8), (const char *)data_02108860, data_0210886c, data_02108874, data_02108880);
}

void Script_ResetSystem(void) {
    OS_ResetSystem(0);
}

void Script_unk_02053acc(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset

