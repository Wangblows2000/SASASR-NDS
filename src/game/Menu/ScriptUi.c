#include <nitro/types.h>
#include "game/Menu/ScriptUi.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Math/Math.h"
#include "engine/Memory/Heap.h"
#include "engine/Script/ScriptVm.h"
#include "game/Menu/ScriptPad.h"
#include "libs/Runtime/fp/f_div.h"
#include "libs/Runtime/fp/f_ftoi.h"
#include "libs/Runtime/fp/f_ftou.h"
#include "libs/Runtime/fp/f_mul.h"

typedef struct A2_Script_SetAnimFrame A2_Script_SetAnimFrame;
typedef struct A2_Script_SetAnimProgress A2_Script_SetAnimProgress;
typedef struct UnkInfo_02055f00 UnkInfo_02055f00;

struct UnkInfo_02055f00 {
    u8 pad0[0x20];
    u8 b20;
};

struct A2_Script_SetAnimFrame { u8 pad[0xc]; u32 *val; s32 mode; };

struct A2_Script_SetAnimProgress { u8 pad[0xc]; u32 *val; s32 mode; };

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_LoadScene(s32 p0, UnkStruct_w15arg *p1) {
    Heap_Push(1);
    ((void (*)(void *, s32, s32, u8))UiSceneManager_LoadScene)(((u8 *)&gUiSceneManager), p1->val[0], 1, p1->val[1]);
    Heap_Pop();
}

void Script_UnloadScene(s32 p0, u8 *p1) {
    UiSceneManager_UnloadScene(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

void Script_unk_0205599c(void) {
}

void Script_unk_020559a0(void) {
}

void Script_PauseScene(s32 p0, u8 *p1) {
    UiSceneManager_PauseScene(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

void Script_ResumeScene(s32 p0, u8 *p1) {
    UiSceneManager_ResumeScene(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

void Script_DisableScene(s32 p0, u8 *p1) {
    UiSceneManager_DisableScene(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

void Script_EnableScene(s32 p0, u8 *p1) {
    UiSceneManager_EnableScene(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_PlayAnim(s32 p0, UnkStruct_w15arg *p1) {
    s32 *v = p1->val;
    if (p1->mode > 4) {
        ((void (*)(void *, s32, s32, s32, u8, BOOL))UiSceneManager_PlayAnim)(((u8 *)&gUiSceneManager), (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], v[4] != 0);
    } else {
        ((void (*)(void *, s32, s32, s32, u8, BOOL))UiSceneManager_PlayAnim)(((u8 *)&gUiSceneManager), (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], TRUE);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_PlayLoopingAnim(s32 p0, UnkStruct_w15arg *p1) {
    s32 *v = p1->val;
    if (p1->mode > 5) {
        UiSceneManager_PlayLoopingAnim(((u8 *)&gUiSceneManager), (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], v[4], v[5], TRUE);
    } else {
        /* volatile read keeps the two call sequences from being merged */
        UiSceneManager_PlayLoopingAnim(((u8 *)&gUiSceneManager), (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], ((volatile s32 *)v)[3], v[4], -1, TRUE);
    }
}

void Script_PlayAnimTo(s32 p0, u8 *p1) {
    UiSceneManager_PlayAnimTo(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4), ((u32)(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8) << 0x18) >> 0x18));
}

#pragma thumb reset

/* full layout of the menu/option callback argument (cf. include/w15/arg.h) */

#pragma thumb on

void Script_PlayAnimAndWait(UnkObj_w16 *o, UnkArg_w16 *p1) {
    if (p1->flag) {
        s32 *v = p1->val;
        if (p1->mode > 4) {
            ((void (*)(void *, s32, s32, s32, u8, BOOL))UiSceneManager_PlayAnim)(((u8 *)&gUiSceneManager), (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], v[4] != 0);
        } else {
            ((void (*)(void *, s32, s32, s32, u8, BOOL))UiSceneManager_PlayAnim)(((u8 *)&gUiSceneManager), (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], TRUE);
        }
        o->state = 2;
        ScriptVariant_SetInt(p1->f14, 0);
    } else if (((BOOL (*)(void *, s32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), p1->val[0])) {
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        o->state = 2;
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_IsAnimFinished(s32 p0, UnkStruct_w15arg *p1) {
    ScriptVariant t;
    BOOL r = FALSE;
    if (((BOOL (*)(void *, s32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), p1->val[0])) {
        r = TRUE;
    }
    t.value = r;
    t.type = 3;
    ScriptVariant_Assign(p1->f14, (u8 *)&t);
    ScriptVariant_dtor((s32)&t);
}

void Script_PauseAnim(s32 p0, u8 *p1) {
    ((s32 (*)())UiSceneManager_PauseAnim)(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

void Script_SetAnimFrame(s32 p0, A_Script_SetAnimFrame *p1) {
s32 *v = p1->val; UiSceneManager_SetAnimProgress(((u8 *)&gUiSceneManager), ((A2_Script_SetAnimFrame *)p1)->val[0], v[1], v[1], 0);
}

void Script_SetAnimProgress(s32 p0, A_Script_SetAnimProgress *p1) {
s32 *v = p1->val; UiSceneManager_SetAnimProgress(((u8 *)&gUiSceneManager), ((A2_Script_SetAnimProgress *)p1)->val[0], v[1], v[2], v[3]);
}

void Script_ShowObject(s32 p0, u8 *p1) {
    UiSceneManager_ShowObject((s32)((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), 1);
}

void Script_HideObject(s32 p0, u8 *p1) {
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), 1);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_SetTextSource(s32 p0, UnkStruct_w15arg *p1) {
    UiSceneManager_SetTextSource((s32)((u8 *)&gUiSceneManager), p1->val[0], p1->val[1]);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_SetText(s32 p0, UnkStruct_w15arg *p1) {
    if (p1->mode == 2) {
        ScriptVariant_SetInt(p1->f14, UiSceneManager_SetText((s32)((u8 *)&gUiSceneManager), p1->val[0], p1->val[1]));
    } else if (p1->mode == 3) {
        ScriptVariant_SetInt(p1->f14, UiSceneManager_SetTextFromScene(((u8 *)&gUiSceneManager), p1->val[0], p1->val[1], p1->val[2]));
    } else {
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

void Script_SetObjectAlpha(s32 p0, u8 *p1) {
    ((s32 (*)())UiSceneManager_SetAnimOverrides)(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), 0xf0);
    s32 t0 = ((s32 (*)())UiSceneManager_EditTransform)(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    if (t0 != 0) {
        ((s32 (*)())_fmul)(0x437f0000, *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4));
        s32 t1 = ((s32 (*)())_ffixu)();
        *(u8 *)((u8 *)t0 + 0xb) = t1;
    }
}

void Script_SetObjectColour(void *unused, UnkArg_02055c9c *arg)
{
    UiKeyframe *o;
    if (arg->mode == 5) {
        ((void (*)(void *, u32, s32))UiSceneManager_SetAnimOverrides)(((u8 *)&gUiSceneManager), arg->pkt->id, 0xf0);
        o = ((UiKeyframe * (*)(void *, u32))UiSceneManager_EditTransform)(((u8 *)&gUiSceneManager), arg->pkt->id);
        if (o == NULL) {
            return;
        }
        o->a = (u8)(255.0f * arg->pkt->a);
        o->r = (u8)(255.0f * arg->pkt->b);
        o->g = (u8)(255.0f * arg->pkt->c);
        o->b = (u8)(255.0f * arg->pkt->d);
    } else if (arg->mode == 4) {
        ((void (*)(void *, u32, s32))UiSceneManager_SetAnimOverrides)(((u8 *)&gUiSceneManager), arg->pkt->id, 0x70);
        o = ((UiKeyframe * (*)(void *, u32))UiSceneManager_EditTransform)(((u8 *)&gUiSceneManager), arg->pkt->id);
        if (o == NULL) {
            return;
        }
        o->r = (u8)(255.0f * arg->pkt->a);
        o->g = (u8)(255.0f * arg->pkt->b);
        o->b = (u8)(255.0f * arg->pkt->c);
    }
}

void Script_SetObjectPosition(s32 p0, u8 *p1) {
    s32 t0 = ((s32 (*)())UiSceneManager_EditTransform)(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    if (t0 != 0) {
        ((s32 (*)())_fdiv)(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4), 0x44f00000);
        s32 t1 = ((s32 (*)())_ffix)();
        *(u32 *)((u8 *)t0 + 0xc) = t1;
        ((s32 (*)())_fdiv)(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8), 0x44870000);
        s32 t2 = ((s32 (*)())_ffix)();
        *(u32 *)((u8 *)t0 + 0x10) = t2;
    }
}

void Script_SetObjectScale(s32 p0, u8 *p1) {
    s32 t0 = ((s32 (*)())UiSceneManager_EditTransform)(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())_ffix)(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4));
        *(u32 *)((u8 *)t0 + 0x14) = t1;
        s32 t2 = ((s32 (*)())_ffix)(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8));
        *(u32 *)((u8 *)t0 + 0x18) = t2;
    }
}

void Script_SetObjectRotation(s32 p0, u8 *p1) {
    s32 t0 = ((s32 (*)())UiSceneManager_EditTransform)(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())_ffix)(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4));
        *(u32 *)((u8 *)t0 + 0x20) = t1;
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_SetTexture(s32 p0, UnkStruct_w15arg *p1) {
    if (p1->mode == 2) {
        UiSceneManager_SwapTexture((s32)((u8 *)&gUiSceneManager), p1->val[0], p1->val[1], FALSE);
        UiSceneManager_SetTexture((s32)((u8 *)&gUiSceneManager), p1->val[0], p1->val[1]);
    } else {
        BOOL b = TRUE;
        s32 *v = p1->val;
        if (v[2] == 0) {
            b = FALSE;
        }
        UiSceneManager_SwapTexture((s32)((u8 *)&gUiSceneManager), (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], b);
        UiSceneManager_SetTexture((s32)((u8 *)&gUiSceneManager), p1->val[0], p1->val[1]);
    }
}

#pragma thumb reset

/* full layout of the menu/option callback argument (cf. include/w15/arg.h) */

#pragma thumb on

void Script_LoadTextureFile(UnkObj_w16 *o, UnkArg_w16 *p1) {
    if (!((BOOL (*)(void *, s32))UiSceneManager_IsTextureLoading)(((u8 *)&gUiSceneManager), p1->val[0])) {
        if (p1->mode == 2) {
            UiSceneManager_LoadTextureFile((s32)((u8 *)&gUiSceneManager), p1->val[0], p1->val[1], TRUE);
        } else {
            BOOL b = TRUE;
            s32 *v = p1->val;
            if (v[2] == 0) {
                b = FALSE;
            }
            UiSceneManager_LoadTextureFile((s32)((u8 *)&gUiSceneManager), (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], b);
        }
        ScriptVariant_SetInt(p1->f14, 1);
    } else {
        o->state = 2;
        ScriptVariant_SetInt(p1->f14, 0);
    }
}

void Script_IsTextureLoading(s32 p0, u8 *p1) {
    ((s32 (*)())UiSceneManager_IsTextureLoading)(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

void Script_IsPointInHitArea(s32 p0, u8 *p1) {
    s32 t0 = UiSceneManager_IsPointInHitArea((s32)((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

void Script_IsPointInPointerArea(s32 p0, u8 *p1) {
    s32 t0 = UiSceneManager_IsPointInPointer((s32)((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

static inline BOOL Check_02055f00(UnkStruct_w15arg *p1, UnkInfo_02055f00 *info) {
    if (QuadBounds_ContainsPoint(p1->val[0], p1->val[1], (Pt_02037420 *)info) && info->b20 == 1) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void Script_IsPointInBounds(s32 p0, UnkStruct_w15arg *p1) {
    UnkInfo_02055f00 info;
    UiSceneManager_GetObjectBounds(((u8 *)&gUiSceneManager), p1->val[2], (UnkInfo_02064de0 *)&info);
    ScriptVariant_SetInt(p1->f14, Check_02055f00(p1, &info));
}

void Script_GetObjectText(s32 p0, u8 *p1) {
    s32 t0 = ((s32 (*)())UiSceneManager_GetText)(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())VMRefString_Create)();
        ScriptVariant_SetRefString(((u8 *)p1 + 0x14), t1);
    }
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_GetSceneString(s32 p0, UnkStruct_w15arg *p1) {
    void *s = (void *)UiSceneManager_GetString(((u8 *)&gUiSceneManager), p1->val[0], p1->val[1]);
    if (s != NULL) {
        ScriptVariant_SetRefString(p1->f14, (s32)((void * (*)(void *))VMRefString_Create)(s));
    }
}

void Script_ReplaceFont(s32 p0, u8 *p1) {
    UiSceneManager_ReplaceFont(((u8 *)&gUiSceneManager), *(u32 *)*(u32 *)((u8 *)p1 + 0xc), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4), *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8));
}

#pragma thumb reset

