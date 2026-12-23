// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudTimeLimit.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct UnkStruct_0200bc24_Glob UnkStruct_0200bc24_Glob;

struct UnkStruct_0200bc24_Glob {
    u8 unk0[0x77c];
    s32 mode;
    u8 unk780[0xc];
    volatile u8 unk78C;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

s32 HudTimeLimit_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudTimeLimit_vtable;
    UiSceneManager_SetTextSource((s32)((u8 *)&gUiSceneManager), 0x522b6cb5, 0);
    return (s32)p0;
}

s32 HudTimeLimit_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudTimeLimit_vtable;
    UiSceneManager_SetTextSource((s32)((u8 *)&gUiSceneManager), 0x522b6cb5, 0);
    _ZdlPv(p0);
    return (s32)p0;
}

void HudTimeLimit_Enter(void) {
}

void HudTimeLimit_Exit(void) {
}

void HudTimeLimit_unk_0200bc1c(void) {
}

void HudTimeLimit_unk_0200bc20(void) {
}

struct UnkStruct_0200bc24_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void Show();
    virtual void Hide();
    u8 unk4[0xca];
    u8 visible : 1;
};

struct UnkStruct_0200bc24_HudTimeLimit_Update {
    u8 unk0[8];
    u32 time;
    u8 unkC[8];
    char buf[8];
    UnkStruct_0200bc24_Obj *obj;
    u8 active;
};

static inline BOOL CanShow_0200bc24(UnkStruct_0200bc24_Glob *g) {
    if (g->unk78C != 0) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL IsActive_0200bc24(UnkStruct_0200bc24_Glob *g, u32 t, u32 en) {
    BOOL ok = CanShow_0200bc24(g);
    return (g->mode == 2 && t != 0 && en != 0 && ok) ? TRUE : FALSE;
}

extern "C" void HudTimeLimit_Update(UnkStruct_0200bc24_HudTimeLimit_Update *s) {
    u32 t = Race_GetTimer((s32)gRace);
    u32 en = Race_CountNotFinished(gRace);
    u32 vis = s->obj->visible;
    BOOL ok;
    UnkStruct_0200bc24_Glob *g;
    if (t > 0xea24) {
        t = 0xea24;
    }
    if (s->time != t) {
        s->time = t;
        OS_SNPrintf(s->buf, 8, data_02103998, (t + 0x3b) / 0x3c);
    }
    g = (UnkStruct_0200bc24_Glob *)gRace;
    if (g->unk78C == 0) {
        ok = TRUE;
    } else {
        ok = FALSE;
    }
    s->active = (g->mode == 2 && t != 0 && en != 0 && ok) ? TRUE : FALSE;
    if ((vis && !s->active) || (!vis && s->active)) {
        if (s->active) {
            s->obj->Show();
        } else {
            s->obj->Hide();
        }
    }
}

void HudTimeLimit_Draw(void) {
}

void HudTimeLimit_Show(void) {
}

void HudTimeLimit_Hide(void) {
}

void HudTimeLimit_OnMessage(s32 p0, s32 p1) {
    if ((s32)p1 != 0) {
        UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0xc60fe87a, 0x76dbcf18, 0x396e38cc, 0, 1);
        return;
    }
    UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0xc60fe87a, 0xfd68adda, 0x8e03d68e, 0, 1);
}

#pragma thumb reset

