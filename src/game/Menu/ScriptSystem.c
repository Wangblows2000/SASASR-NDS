#include <nitro/types.h>
#include "game/Menu/ScriptSystem.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Movie/Movie.h"
#include "engine/Script/ScriptVm.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/NetErrorMenu.h"
#include "game/Menu/ScriptManager.h"
#include "game/Menu/ScriptPad.h"
#ifdef PLATFORM_DC
#include "local_session.h"
#define SCRIPT_KEY(key) LocalSession_RedirectScript(key)    /* wireless menus -> local lobby */
#else
#define SCRIPT_KEY(key) (key)
#endif

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_StartScript(s32 p0, UnkStruct_w15arg *p1) {
    if (p1->mode == 1) {
        ScriptManager_StartByKey(SCRIPT_KEY(p1->val[0]), 1);
    } else {
        ScriptManager_StartByKey(SCRIPT_KEY(p1->val[0]), p1->val[1]);
    }
}

void Script_StopScript(s32 p0, u8 *p1) {
    ((s32 (*)())ScriptManager_Stop)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc), p1);
}

void Script_IsScriptFinished(s32 p0, u8 *p1) {
    s32 t0 = ScriptManager_IsRunning(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    s32 v1 = 1;
    if (t0 != 0) {
        v1 = 0;
    }
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), v1);
}

void Script_SetNextState(s32 p0, u8 *p1) {
    ((s32 (*)())MainLoop_SetNextState)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc), p1);
}

void Script_FadeScreen(s32 p0, u8 *p1) {
    s32 v0 = 0;
    if (*(u32 *)*(u32 *)((u8 *)p1 + 0xc) != 0) {
        v0 = 0x1f;
    }
    ScreenFade_FadeTo((u8 *)*(u32 *)((u8 *)&gScreenFade), 0x7fff, ((u32)(v0 << 0x18) >> 0x18), 0x2000);
    *(u8 *)((u8 *)*(u32 *)((u8 *)&gScreenFade) + 0x12) = 1;
}

void Script_IsFadeFinished(s32 p0, s32 p1) {
    s32 v0 = 1;
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)&gScreenFade) + 0x11) != 0) {
        v0 = 0;
    }
    ((s32 (*)())ScriptVariant_SetInt)(((u8 *)p1 + 0x14), v0, v0);
}

void Script_GetFrontEndEntryPoint(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u32 *)((u8 *)&gFrontEndEntryPoint));
}

void Script_GetFrontEndEntryOption(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), *(u32 *)((u8 *)&gFrontEndEntryOption));
}

void Script_SetScriptsPaused(s32 p0, u8 *p1) {
    s32 v0 = *(u32 *)*(u32 *)((u8 *)p1 + 0xc);
    if ((u32)*(u32 *)*(u32 *)((u8 *)p1 + 0xc) >= (u32)1) {
        v0 = 1;
    } else {
        v0 = 0;
    }
    ((s32 (*)())ScriptManager_SetPaused)(v0, p1);
}

#pragma thumb reset

