/* The two HUDs of a race with two views; see local_hud.h.
 *
 * The HUD globals of the game are exchanged as a whole: gRace->hud, the scene manager with the
 * message scene, the registry that finds the objects of that scene, and three element pointers.
 * Texture, sprite and text data is shared by both players. */
#include "engine/Graphics/Ui/UiRenderer.h"
#include "game/HUD/MinimapItem.h"
#include "game/Racer/Racer.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "game/Results/ResultsPanel.h"
#include "local_hud.h"
#include "local_session.h"

#include "dc_vram.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/Ui/UiDrawLayer.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Graphics/Ui/UiScene.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Memory/Heap.h"
#include "engine/Sprite/Sprite.h"
#include "game/HUD/Hud.h"
#include "game/HUD/HudBoostLines.h"
#include "game/HUD/HudLapPosition.h"
#include "game/HUD/HudMinimap.h"
#include "game/HUD/HudRainbow.h"
#include "game/HUD/HudTimeLimit.h"
#include "game/HUD/MinimapBackground.h"
#include "game/Race/Race.h"
#include "libs/NitroSystem/g2d/g2d_OAM.h"

#define SCENE_HUD 0x81b5abbd

/* Element numbers of Hud_AddElement. */
enum { HUD_LAP_POSITION = 1, HUD_MINIMAP = 8, HUD_RAINBOW = 10, HUD_WIN_STARS = 11, HUD_BOOST_LINES = 12 };
#define EFFECT_MASK (1 << HUD_RAINBOW | 1 << HUD_WIN_STARS | 1 << HUD_BOOST_LINES)

#define FIELD(p, off, type) (*(type *)((u8 *)(p) + (off)))
#define LIST_EYE(list) ((u8 *)(list) + 0x2038)      /* RenderList.view.eye */
enum { OAM_CACHE_BYTES = 0x540, OAM_CACHE_TABLE = 0x100 };    /* NNSiG2dOamCache, one per engine */
enum { EYE_BYTES = 12, BASIS_BYTES = 36, OAM_BYTES = 0x400, MAX_ICONS = 25 };

void *_Znwm(unsigned long size);
void *_Znam(unsigned long size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
void *memset(void *dst, int value, unsigned int size);
void *memcpy(void *dst, const void *src, unsigned int size);

extern Race *gRace;
extern RenderList *gRenderList;
extern UiSceneManager gUiSceneManager;
extern UiObjectRegistry gUiObjects;
extern Minimap *gMinimap;
extern struct HudWinStars *gHudWinStars;
extern u8 gUiCurrentPackage[];
extern u8 sOamManagerMain[], sOamManagerSub[];

typedef struct Context {
    UiSceneManager scenes;
    UiObjectRegistry objects;
    u8 needsSort[2], hasAppended[2];
    void *rainbow, *winStars, *boostLines;
    Hud *hud;
} Context;

typedef struct PlayerView {
    u8 basis[BASIS_BYTES], eye[EYE_BYTES];
} PlayerView;

static struct {
    Hud *second;                /* NULL: no race with two players */
    Context other;              /* that of the player who is not selected */
    u8 selected;
    u8 drawing;
    PlayerView views[LOCAL_PLAYERS];
    Racer *racer2;
    UiTextureDef place;         /* finish place of player 2; the scenes share the resource */
} sHud;

DcSplit *dc_split;

/* --- selection ---------------------------------------------------------------------------------- */

static void exchange(void *a, void *b, u32 words)
{
    u32 *x = a, *y = b;
    while (words--) {
        u32 t = *x;
        *x++ = *y;
        *y++ = t;
    }
}

#define EXCHANGE(a, b) exchange(&(a), &(b), sizeof(b) / 4)

int LocalHud_Select(int player)
{
    int before = sHud.selected;
    Context *c = &sHud.other;
    int i;

    if (sHud.second == NULL || player == before)
        return before;
    sHud.selected = (u8)player;
    EXCHANGE(gUiSceneManager, c->scenes);
    EXCHANGE(gUiObjects, c->objects);
    for (i = 0; i < 2; i++) {
        u8 t = gUiNeedsFullSort[i];
        gUiNeedsFullSort[i] = c->needsSort[i];
        c->needsSort[i] = t;
        t = sHasAppended[i];
        sHasAppended[i] = c->hasAppended[i];
        c->hasAppended[i] = t;
    }
    EXCHANGE(gHudRainbow, c->rainbow);
    EXCHANGE(gHudWinStars, c->winStars);
    EXCHANGE(gHudBoostLines, c->boostLines);
    EXCHANGE(gRace->hud, c->hud);
    return before;
}

BOOL LocalHud_BeginSecond(void)
{
    if (sHud.second == NULL || sHud.selected != 0 || sHud.drawing || LocalPlayer_InRacer())
        return FALSE;
    LocalHud_Select(1);
    return TRUE;
}

void LocalHud_EndSecond(void)
{
    LocalHud_Select(0);
}

/* --- set-up ------------------------------------------------------------------------------------- */

static HudElement *element_of(const Hud *hud, int type)
{
    s32 i;
    for (i = 0; i < hud->elementCount; i++) {
        if (hud->elements[i] != NULL && hud->elements[i]->mask == 1 << type)
            return hud->elements[i];
    }
    return NULL;
}

/* As Hud_ctor, but the package and the backgrounds are those of the first HUD. */
static void make_hud(Hud *hud, const Hud *first, Racer *racer)
{
    static const u32 kHidden[] = { 0x6d1ea16e, 0x810ae9dc, 0x28e9fb04, 0x8755e7cb };
    int i;

    memcpy(hud, first, sizeof(Hud));
    hud->racer = racer;
    hud->enabledMask = 0;
    hud->elementCount = 0;
    hud->elements = _Znam(hud->elementCapacity * sizeof(HudElement *));
    memset(hud->elements, 0, hud->elementCapacity * sizeof(HudElement *));
    hud->lapTimeSource.text = hud->lapTimeText;
    memset(&hud->messages.entries, 0, sizeof(hud->messages.entries));
    hud->messages.hud = hud;
    hud->messages.count = hud->messages.head = hud->messages.timer = hud->messages.state = 0;
    hud->messages.isWrongWay = hud->messages.isShowingWrongWay = 0;
    hud->messages.textSource.text = hud->messages.text;
    hud->countdownFrame = -1;

    UiSceneManager_LoadScene((UnkMgr_02064a0c *)&gUiSceneManager, SCENE_HUD, 1, 1);
    for (i = 0; i < 4; i++)
        UiSceneManager_HideObject((s32)&gUiSceneManager, kHidden[i], 1);
    UiSceneManager_SetTextSource((s32)&gUiSceneManager, 0x67eeada2, (s32)&hud->lapTimeSource);
}

static void add_elements(Hud *hud, const Hud *first)
{
    int i;
    for (i = 0; i < first->elementCount; i++) {
        const HudElement *e = first->elements[i];
        const HudLapPosition *lap = (const HudLapPosition *)e;
        u8 parts[4] = { 0, 0, 0, 0 };
        int type = 0;
        if (e == NULL || e->mask == 1 << HUD_MINIMAP)       /* the map serves both players */
            continue;
        while (!(e->mask >> type & 1))
            type++;
        if (type == HUD_LAP_POSITION) {
            parts[0] = lap->position != NULL;
            parts[1] = lap->lap != NULL;
        }
        Hud_AddElement((Mgr_02007af4 *)hud, type, (s32)parts);
    }
    for (i = 0; i < hud->elementCount; i++)
        hud->elements[i]->vtable->Enter(hud->elements[i]);
}

void LocalHud_Init(void *racer2)
{
    Hud *first = gRace->hud;
    UiScene *scene;
    UiSceneRes *res;
    u32 key = SCENE_HUD;
    u32 package = *(u32 *)gUiCurrentPackage;

    LocalHud_Shutdown();
    scene = UiSceneManager_FindScene((UnkTree_02064f04 *)&gUiSceneManager, &key);
    if (first == NULL || scene == NULL)
        return;
    res = scene->res;

    /* The map has one local racer, and the last human to be added took the place of the first. */
    Racer_SetMinimapType((s32)racer2, MINIMAP_ITEM_RACER);
    Racer_SetMinimapType((s32)first->racer, MINIMAP_ITEM_LOCAL_RACER);
    if (gMinimap != NULL && gMinimap->localItem != NULL)
        MinimapItem_Show((u8 *)gMinimap->localItem);    /* HudMinimap_Enter did not know it */

    Heap_Push(1);
    dc_split = _Znwm(sizeof(DcSplit));
    memset(dc_split, 0, sizeof(DcSplit));
    memset(&sHud, 0, sizeof(sHud));
    sHud.racer2 = racer2;
    sHud.second = _Znwm(sizeof(Hud));
    sHud.other.hud = sHud.second;
    UiSceneManager_ctor((u8 *)&sHud.other.scenes);
    /* The layer lives at the address of the global one once this context is selected. */
    *(u32 *)gUiCurrentPackage = (u32)first->package;
    scene = UiScene_ctor(_Znwm(sizeof(UiScene)), (void *)res);
    *(u32 *)gUiCurrentPackage = package;
    sHud.other.scenes.sceneRoot = scene;

    LocalHud_Select(1);
    make_hud(sHud.second, first, racer2);
    Heap_Pop();
    add_elements(sHud.second, first);
    Hud_EnableElements(sHud.second);
    LocalHud_Select(0);
}

void LocalHud_Shutdown(void)
{
    Hud *hud = sHud.second;
    UiScene *scene;
    int i;

    if (hud == NULL)
        return;
    LocalHud_Select(1);
    for (i = 0; i < hud->elementCount; i++) {
        if (hud->elements[i] != NULL)
            hud->elements[i]->vtable->deletingDtor(hud->elements[i]);
    }
    scene = gUiSceneManager.sceneRoot;
    UiSceneManager_UnloadScene(&gUiSceneManager, SCENE_HUD);
    UiScene_dtor((u8 *)scene);
    _ZdlPv(scene);
    LocalHud_Select(0);
    _ZdaPv(hud->elements);
    _ZdlPv(hud);
    sHud.second = NULL;
    _ZdlPv(dc_split);
    dc_split = NULL;
}

/* --- messages ------------------------------------------------------------------------------------ */

void LocalHud_UpdateScene(void)
{
    if (sHud.second == NULL)
        return;
    LocalHud_Select(1);
    UiSceneManager_Update(&gUiSceneManager);
    LocalHud_Select(0);
}

/* The finish sign with the place, as ResultsPanel_Open shows it. */
void LocalHud_ShowPlace(int player, s32 place)
{
    int before;
    UiTexture *sign;
    if (sHud.second == NULL)
        return;
    if (place < 1) place = 1;
    if (place > 6) place = 6;
    before = LocalHud_Select(player);
    sign = (UiTexture *)UiObjectRegistry_Find(&gUiObjects, 0x8d273a4a);
    if (player == 1 && sign != NULL && sign->textureDef != &sHud.place) {
        sHud.place = *sign->textureDef;
        sign->textureDef = &sHud.place;
    }
    UiSceneManager_SwapTexture((s32)&gUiSceneManager, 0x8d273a4a, kResultsPlaceTextures[place - 1], 0);
    UiSceneManager_SetTexture((s32)&gUiSceneManager, 0x8d273a4a, kResultsPlaceTextures[place - 1]);
    UiSceneManager_PlayAnim(&gUiSceneManager, 0x91081d04, 0x60b1fef3, 0x797fa9cc, 0, 1);
    LocalHud_Select(before);
}

/* The pause menu belongs to the same scene. It is for both players and fills the picture; the
 * messages are hidden then. */
BOOL LocalHud_DrawScenes(s32 list)
{
    int i;
    if (sHud.second == NULL || !LocalSplit_IsSplit() || gRace->paused)
        return FALSE;
    for (i = 0; i < LOCAL_PLAYERS; i++) {
        LocalHud_Select(i);
        dc_ui_begin_half(i);
        UiSceneManager_Draw((s32)&gUiSceneManager, list);
    }
    LocalHud_Select(0);
    dc_ui_begin(0, 0);
    return TRUE;
}

/* --- map ------------------------------------------------------------------------------------------ */

/* Icons and scroll for a player. The map follows its local item, so that one is exchanged for the
 * map of player 2. The icons turn a little with each update, which must count only once. */
static void place_map(HudMinimap *map, int player, BOOL keepAngles)
{
    Minimap *m = gMinimap;
    MinimapItem *own = m->localItem, *all[MAX_ICONS];
    s32 angles[MAX_ICONS], ownType = 0, ownPriority = 0;
    int i, count = 0, at = -1;

    for (i = 0; i < m->count && count < MAX_ICONS - 1; i++) {
        if (m->items[i]->owner == sHud.racer2 && m->items[i]->type != 7)
            at = i;
        all[count++] = m->items[i];
    }
    if (own != NULL)
        all[count++] = own;
    for (i = 0; i < count; i++)
        angles[i] = all[i]->sprite != NULL ? all[i]->sprite->rotation : 0;

    if (player == 1 && at >= 0 && own != NULL) {
        MinimapItem *two = m->items[at];
        ownType = own->type;
        ownPriority = own->sprite->priority;
        own->type = two->type;
        own->sprite->priority = two->sprite->priority;
        two->type = ownType;
        two->sprite->priority = ownPriority;
        m->localItem = two;
        m->items[at] = own;
    }
    ((HudElement *)map)->vtable->Update((HudElement *)map, player == 1 ? sHud.racer2 : gRace->hud->racer);
    if (keepAngles) {
        for (i = 0; i < count; i++) {
            if (all[i]->sprite != NULL)
                all[i]->sprite->rotation = angles[i];
        }
    }
}

/* Undoes the exchange of place_map; drawing sorts the list, so the item is looked for again. */
static void restore_map(MinimapItem *own)
{
    Minimap *m = gMinimap;
    MinimapItem *two = m->localItem;
    int i;

    if (two == own || own == NULL)
        return;
    for (i = 0; i < m->count; i++) {
        if (m->items[i] == own) {
            s32 type = own->type, priority = own->sprite->priority;
            own->type = two->type;
            own->sprite->priority = two->sprite->priority;
            two->type = type;
            two->sprite->priority = priority;
            m->items[i] = two;
            m->localItem = own;
            return;
        }
    }
}

/* --- sprites ------------------------------------------------------------------------------------- */

void LocalHud_KeepView(int player)
{
    memcpy(sHud.views[player].basis, &gCameraBasis, BASIS_BYTES);
    memcpy(sHud.views[player].eye, LIST_EYE(gRenderList), EYE_BYTES);
}

static void set_view(const PlayerView *v)
{
    memcpy(&gCameraBasis, v->basis, BASIS_BYTES);
    memcpy(LIST_EYE(gRenderList), v->eye, EYE_BYTES);
}

static void reset_oam(void)
{
    NNS_G2dResetOamManagerBuffer((NNSG2dOamManagerInstance *)sOamManagerMain);
    NNS_G2dResetOamManagerBuffer((NNSG2dOamManagerInstance *)sOamManagerSub);
}

/* Moves what was drawn since reset_oam to a table of its own. */
static void take_sprites(int player, int set)
{
    int engine;
    for (engine = 0; engine < 2; engine++) {
        DcSpriteSet *s = &dc_split->sprites[engine][player][set];
        const u8 *manager = engine ? sOamManagerSub : sOamManagerMain;
        int count = FIELD(manager, 8, u16) - FIELD(manager, 4, u16);    /* next free, first */
        s->count = (u16)(count < 0 ? 0 : count > 128 ? 128 : count);
        s->blend = *(vu16 *)DSREG(0x04000050 + engine * 0x1000);
        s->weights = *(vu16 *)DSREG(0x04000052 + engine * 0x1000);
        if (s->count != 0)
            memcpy(s->oam, (const u8 *)oamCache_ + engine * OAM_CACHE_BYTES + OAM_CACHE_TABLE, OAM_BYTES);
    }
    reset_oam();
}

static void draw_elements(Hud *hud, BOOL effects)
{
    s32 i;
    for (i = 0; i < hud->elementCount; i++) {
        HudElement *e = hud->elements[i];
        if (((e->mask & EFFECT_MASK) != 0) == effects && (hud->enabledMask & e->mask) &&
            hud->isScreenVisible[e->screen ? 1 : 0])
            e->vtable->Draw(e);
    }
}

static void draw_player(int player, s32 steps, HudMinimap *map)
{
    vu32 *blend = (vu32 *)DSREG(0x04000050);
    u32 before = *blend;
    LocalContext saved;
    Hud *hud;
    int i;

    LocalPlayer_Enter(&saved, player == 1 ? sHud.racer2 : gRace->hud->racer);
    LocalHud_Select(player);
    set_view(&sHud.views[player]);
    hud = gRace->hud;
    if (hud->isEntered) {
        MinimapItem *own = gMinimap != NULL ? gMinimap->localItem : NULL;
        hud->isEntered = 0;             /* update only */
        Hud_Draw(hud, steps);
        hud->isEntered = 1;

        /* What the vertical blank does for the one HUD of the original. */
        if (gHudRainbow != NULL)
            HudRainbow_ApplyBlend((u8 *)gHudRainbow);
        if (gHudBoostLines != NULL)
            HudBoostLines_ApplyBlend((u8 *)gHudBoostLines);

        reset_oam();
        if (map != NULL && gMinimap != NULL && (player == 1 || steps == 0))
            place_map(map, player, TRUE);
        MinimapBackground_VBlank();
        for (i = 0; i < 4; i++)
            dc_split->map[player][i] = *(vu32 *)DSREG(0x04001020 + i * 4);
        draw_elements(hud, FALSE);
        if (player == 1 && map != NULL && gMinimap != NULL) {
            HudElement *e = (HudElement *)map;
            if (gRace->hud->isScreenVisible[1])
                e->vtable->Draw(e);
            restore_map(own);
        }
        take_sprites(player, DC_SET_HUD);
        draw_elements(hud, TRUE);
        take_sprites(player, DC_SET_EFFECT);
    }
    LocalHud_Select(0);
    LocalPlayer_Leave(&saved);
    *blend = before;
}

BOOL LocalHud_Draw(void *drawn, s32 steps)
{
    PlayerView view;
    HudMinimap *map;
    int i;

    if (dc_split == NULL || sHud.drawing || drawn != (void *)gRace->hud)
        return FALSE;
    dc_split->active = LocalSplit_IsSplit();
    if (!dc_split->active)
        return FALSE;
    sHud.drawing = 1;
    memcpy(view.basis, &gCameraBasis, BASIS_BYTES);
    memcpy(view.eye, LIST_EYE(gRenderList), EYE_BYTES);
    map = (HudMinimap *)element_of(gRace->hud, HUD_MINIMAP);
    /* Player 1 last: scroll registers and icons stay as the original leaves them. */
    draw_player(1, steps, map);
    draw_player(0, steps, map);
    set_view(&view);
    for (i = 0; i < LOCAL_PLAYERS; i++) {
        const LocalHudState *state = LocalSession_GetHud(i);
        dc_split->fade[i] = (float)state->fade * (1.0f / 4096.0f);
        dc_split->fade_black[i] = state->fadeToBlack;
    }
    sHud.drawing = 0;
    return TRUE;
}
