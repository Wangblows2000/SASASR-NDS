// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/Hud.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "libs/MSL/common/printf.h"

typedef struct UnkHash_02007f98 UnkHash_02007f98;

struct UnkHash_02007f98 { u32 v; };

extern "C" void _ZdlPv(void *p);

struct UnkItem_02007f98 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void SetVisible(BOOL on);
};

typedef struct {
    u8 pad0[0x40];
    s32 count;
    u8 pad44[4];
    UnkItem_02007f98 **items;
} UnkOwner_02007f98_HudMessageQueue_Update;

#pragma thumb on

static inline void SetVisible_02007f98(UnkOwner_02007f98_HudMessageQueue_Update *p, BOOL on)
{
    s32 i;
    for (i = 0; i < p->count; i++) {
        if (p->items[i] != 0)
            p->items[i]->SetVisible(on);
    }
}

static inline void FormatA_02007f98(char *dst, char *end, const char *fmt, const char *arg)
{
    if (fmt == NULL || dst == NULL)
        return;
    while (*fmt != 0) {
        if (fmt[0] == '{' && fmt[1] == '0' && fmt[2] == '}') {
            while (*arg != 0) {
                *dst = *arg++;
                if (dst < end)
                    dst++;
            }
            fmt += 3;
        } else {
            *dst = *fmt++;
            if (dst < end)
                dst++;
        }
    }
    *dst = 0;
}

static inline void FormatW_02007f98(char *dst, char *end, const char *fmt, const u16 *arg)
{
    if (fmt == NULL || dst == NULL)
        return;
    while (*fmt != 0) {
        if (fmt[0] == '{' && fmt[1] == '0' && fmt[2] == '}') {
            while (*arg != 0) {
                *dst = *arg++;
                if (dst < end)
                    dst++;
            }
            fmt += 3;
        } else {
            *dst = *fmt++;
            if (dst < end)
                dst++;
        }
    }
    *dst = 0;
}

void HudMessageQueue_Update(HudMessageQueue *o)
{
    UnkHash_02007f98 text;
    s32 kind;
    s32 time;
    BOOL found;
    switch (o->state) {
    case 0: {
        found = FALSE;
        if (o->count > 0) {
            s32 idx = o->head;
            found = TRUE;
            text.v = o->entries[idx].textKey;
            kind = o->entries[idx].who;
            time = o->entries[idx].frames;
            idx++;
            o->head = idx;
            if (idx == 4)
                o->head = 0;
            o->count--;
        } else if (o->isWrongWay) {
            text.v = 0x939e2c68;
            found = TRUE;
            kind = -1;
            time = -1;
            o->isShowingWrongWay = 1;
        }
        if (!found)
            break;
        o->timer = time;
        if (kind == -1) {
            UiSceneManager_SetTextSource((s32)((u8 *)&gUiSceneManager), 0xaba5b170, 0);
            UiSceneManager_SetText((s32)((u8 *)&gUiSceneManager), 0xaba5b170, text.v);
        } else {
            if (kind >= 0) {
                const char *arg = (const char *)UiSceneManager_GetString(((u8 *)&gUiSceneManager), 0x81b5abbd, kCharacterNameTextKeys[kind]);
                char *dst = o->text;
                char *end = &o->text[sizeof(o->text) - 1];
                o->text[0] = 0;
                FormatA_02007f98(dst, end, (const char *)UiSceneManager_GetString(((u8 *)&gUiSceneManager), 0x81b5abbd, text.v), arg);
                UiSceneManager_SetTextSource((s32)((u8 *)&gUiSceneManager), 0xaba5b170, (s32)((u8 *)&o->textSource));
            } else if (kind < -90) {
                const u16 *arg = (const u16 *)NetSession_GetPlayerName(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), kind + 100);
                char *dst = o->text;
                char *end = &o->text[sizeof(o->text) - 1];
                o->text[0] = 0;
                FormatW_02007f98(dst, end, (const char *)UiSceneManager_GetString(((u8 *)&gUiSceneManager), 0x81b5abbd, text.v), arg);
                UiSceneManager_SetTextSource((s32)((u8 *)&gUiSceneManager), 0xaba5b170, (s32)((u8 *)&o->textSource));
            }
        }
        UiSceneManager_ShowObject((s32)((u8 *)&gUiSceneManager), 0x0b8b652e, 1);
        UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x0b8b652e, 0x87ea5032, 0xd5af5591, 0, 1);
        o->state = 1;
        SetVisible_02007f98((UnkOwner_02007f98_HudMessageQueue_Update *)o->hud, TRUE);
        return;
    }
    case 1:
        if (((BOOL (*)(void *, u32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), 0x0b8b652e)) {
            o->state = 2;
            return;
        }
        break;
    case 2: {
        BOOL done = FALSE;
        if (--o->timer == 0)
            done = TRUE;
        if (gRace->state == 3)
            done = TRUE;
        if (o->isShowingWrongWay && (!o->isWrongWay || o->count > 0))
            done = TRUE;
        if (done) {
            o->isShowingWrongWay = 0;
            UiSceneManager_PlayAnim(((u8 *)&gUiSceneManager), 0x0b8b652e, 0xcf96ea4e, 0x06d2f3e6, 0, 1);
            o->state = 3;
            SetVisible_02007f98((UnkOwner_02007f98_HudMessageQueue_Update *)o->hud, FALSE);
            return;
        }
        break;
    }
    case 3:
        if (((BOOL (*)(void *, u32))UiSceneManager_IsAnimFinished)(((u8 *)&gUiSceneManager), 0x0b8b652e))
            o->state = 0;
        break;
    }
}

s32 Drawable_GetBounds(void) {
    return 0;
}

s32 Drawable_unk_02008278(void) {
    return 0;
}

void Drawable_DrawAsync(void) {
    ((s32 (*)(...))RenderList_OnAsyncDrawDone)(*(u32 *)((u8 *)&gRenderList));
}

void UiTextSource_GetText(u8 *p0, u8 *p1) {
    sprintf((char *)(*(u32 *)p1), (const char *)data_021031bc, *(u32 *)((u8 *)p0 + 0x4));
}

s32 Drawable_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove((RenderList *)*(u32 *)((u8 *)&gRenderList), (Drawable *)p0);
    _ZdlPv(p0);
    return (s32)p0;
}

s32 Drawable_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove((RenderList *)*(u32 *)((u8 *)&gRenderList), (Drawable *)p0);
    return (s32)p0;
}

s32 UiTextSource_deletingDtor(s32 p0) {
    ((void (*)(...))_ZdlPv)();
    return (s32)p0;
}

#pragma thumb reset

