/* Where the content of the two former screens goes on the single picture.
 *
 * Both DS screens are 256 x 192 pixels and the picture is 640 x 480, so 2.5 output pixels per DS
 * pixel fill it. The tables below take rectangles out of a DS screen and give them a place and a
 * scale; whatever no rectangle covers is not shown.
 *
 * Race: the 3D view fills the picture. The upper-screen elements were designed around the car and
 * stay where they are (item on the left, position and lap on the right, rear warnings below).
 * From the lower screen only the information is kept, not its background: timers or mission stars in
 * the lower left corner, the whole map in the lower right corner, battle health at the right edge
 * above the map. The top centre stays free for the messages and the mission clock of the upper
 * screen, the middle of the bottom edge for the rear warnings. The button prompt of the All-Star
 * moves is above the timers, and the map is below the pause menu.
 *
 * Menus: the game draws both screens with the 3D engine. The lower screen has the lists the player
 * uses, the upper one a title and a card that describes the selection. They are put together as
 * title row, card column on the left, list column on the right and button hints in the bottom row,
 * on the background of the lower screen. */
#include <nitro/types.h>
#include "engine/Graphics/Display.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiScene.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Graphics/Ui/types.h"
#include "game/HUD/Hud.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/ScreenManager.h"
#include "game/Race/Race.h"
#include "game/Track/TrackTable.h"
#include "dc_vram.h"
#include "local_session.h"

extern ScreenManager *gScreenManager;
extern Race *gRace;
extern TrackTable *gTrackTable;
extern UiSceneManager gUiSceneManager;

void gfx3d_set_viewport(float x, float y, float w, float h);

/* The header declares the object as a pointer. */
#define MAIN_LOOP (*(const MainLoop *)&gMainLoop)

#define MAIN 0
#define SUB 1
#define DISPCNT(engine) (*(vu32 *)DSREG(0x04000000 + (engine) * 0x1000))

/* --- 2D layers -------------------------------------------------------------------------------- */

typedef enum Layout {
    LAYOUT_PLAIN,       /* start-up and everything not listed: the main screen */
    LAYOUT_NOTICE,      /* a text page on the lower screen (connection error) */
    LAYOUT_LOADING,
    LAYOUT_RACE,
    LAYOUT_ARENA,       /* as RACE, for the maps that do not scroll */
    LAYOUT_RESULTS,     /* lap time table */
    LAYOUT_SPLIT,       /* two views, see add_half */
    LAYOUT_SPLIT_ARENA,
    LAYOUT_PAUSED       /* nothing of the HUD may lie over the pause menu and its question */
} Layout;

/* Elements that share places on the lower screen. A row with a mask is used when the race has one
 * of these elements; the numbers are the types of Hud_AddElement. */
#define HUD_RACE_TIMER (1 << 2)
#define HUD_BATTLE (1 << 3)
#define HUD_MISSION (1 << 4)
#define HUD_NO_BATTLE (1 << 5)      /* set by dc_layout_select when HUD_BATTLE is not */
#define HUD_ANY 0

typedef struct Row {
    u8 layout, engine;
    u8 layers;                          /* bit per DC_LAYER_* */
    u8 hud;
    DcRegion region;
} Row;

#define L(layer) (1 << DC_LAYER_##layer)
#define L_ALL 0x1f
#define FULL_SCREEN { 0, 0, 256, 192, 0, 0, 2.5f, 2.5f, 0 }

static const Row kRows[] = {
    { LAYOUT_PLAIN, MAIN, L_ALL, HUD_ANY, FULL_SCREEN },

    { LAYOUT_NOTICE, SUB, L(BG0), HUD_ANY, FULL_SCREEN },

    /* White page with the logo in its middle, where the main screen has the loading text. The page
     * colour fills the picture and the logo moves up. */
    { LAYOUT_LOADING, SUB, L(BG3), HUD_ANY, { 0, 0, 8, 8, 0, 0, 80, 60, 0 } },
    { LAYOUT_LOADING, SUB, L(BG3), HUD_ANY, { 40, 56, 216, 136, 144, 8, 2, 2, 0 } },
    { LAYOUT_LOADING, MAIN, L_ALL, HUD_ANY, FULL_SCREEN },

    { LAYOUT_RACE, MAIN, L_ALL, HUD_ANY, FULL_SCREEN },
    { LAYOUT_ARENA, MAIN, L_ALL, HUD_ANY, FULL_SCREEN },
    { LAYOUT_RESULTS, MAIN, L_ALL, HUD_ANY, FULL_SCREEN },

    /* The timer bar is as wide as the screen; its halves (race time, lap time) are stacked. They share
     * the frame line at 128..130. The frame of the map begins right below and beside both bars. */
    { LAYOUT_RACE, SUB, L(OBJ), HUD_RACE_TIMER, { 0, 0, 131, 27, 8, 390, 1.5f, 1.5f, 0 } },
    { LAYOUT_RACE, SUB, L(OBJ), HUD_RACE_TIMER, { 128, 0, 256, 27, 14, 430, 1.5f, 1.5f, 0 } },
    { LAYOUT_RACE, SUB, L(OBJ), HUD_MISSION, { 0, 0, 194, 25, 8, 430, 1.5f, 1.5f, 0 } },
    { LAYOUT_ARENA, SUB, L(OBJ), HUD_MISSION, { 0, 0, 194, 25, 8, 430, 1.5f, 1.5f, 0 } },
    { LAYOUT_ARENA, SUB, L(OBJ), HUD_BATTLE, { 0, 0, 52, 192, 559, 0, 1.4f, 1.4f, 0 } },
    { LAYOUT_RACE, SUB, L(OBJ), HUD_BATTLE, { 0, 0, 52, 192, 559, 0, 1.4f, 1.4f, 0 } },

    /* The whole map, up to 132 pixels wide and high with its lower right corner at (184, 166), see
     * minimap.c; that of an arena is at (69..184, 50..166). Around it is room for the icons, but the
     * health bar reaches to 43. */
    { LAYOUT_RACE, SUB, L(BG2) | L(OBJ), HUD_NO_BATTLE, { 38, 31, 196, 176, 436, 291, 1.3f, 1.3f, 0 } },
    { LAYOUT_RACE, SUB, L(BG2) | L(OBJ), HUD_BATTLE, { 44, 31, 196, 176, 443.8f, 291, 1.3f, 1.3f, 0 } },
    { LAYOUT_ARENA, SUB, L(BG2) | L(OBJ), HUD_ANY, { 60, 38, 196, 176, 465, 300, 1.3f, 1.3f, 0 } },

    /* The wide gap between the names and the times is left out. */
    { LAYOUT_RESULTS, SUB, L(OBJ), HUD_ANY, { 12, 14, 52, 184, 460, 130, 1.25f, 1.25f, 0.5f } },
    { LAYOUT_RESULTS, SUB, L(OBJ), HUD_ANY, { 150, 14, 244, 184, 510, 130, 1.25f, 1.25f, 0.5f } },
};

#define ROW_COUNT ((int)(sizeof kRows / sizeof kRows[0]))
#define LAYERS_PER_ENGINE DC_LAYER_COUNT
#define MAX_REGIONS 6

static DcRegion sRegions[2][LAYERS_PER_ENGINE][MAX_REGIONS];
static u8 sRegionCount[2][LAYERS_PER_ENGINE];
static s32 sCurrent = -1;               /* layout and elements the lists were made for */

/* Two views of 640 x 240, one above the other. The car is in the middle of the lower half of a view
 * and the road ahead above it, so everything goes to the corners: item at the top left, position and
 * lap at the top right, times at the bottom left, map at the bottom right. y0 is the top of the view. */
typedef struct HalfRow {
    u8 layout;                          /* 0: both */
    u8 engine, layer;                   /* layer of player 1 */
    u8 hud;
    DcRegion region;
} HalfRow;

static const HalfRow kHalf[] = {
    { 0, MAIN, DC_LAYER_SPLIT_EFFECT, HUD_ANY, { 0, 0, 256, 192, 0, 0, 2.5f, 1.25f, 0 } },
    { 0, MAIN, DC_LAYER_SPLIT_OBJ, HUD_ANY, { 0, 0, 128, 192, 12, 8, 1.5f, 1.5f, 0 } },
    { 0, MAIN, DC_LAYER_SPLIT_OBJ, HUD_ANY, { 184, 6, 256, 192, 520, 8, 1.5f, 1.5f, 0 } },
    { 0, SUB, DC_LAYER_SPLIT_OBJ, HUD_RACE_TIMER, { 0, 0, 131, 27, 9, 160, 1.25f, 1.25f, 0 } },
    { 0, SUB, DC_LAYER_SPLIT_OBJ, HUD_RACE_TIMER, { 128, 0, 256, 27, 12, 194, 1.25f, 1.25f, 0 } },
    { 0, SUB, DC_LAYER_SPLIT_OBJ, HUD_BATTLE, { 0, 0, 52, 192, 12, 100, 0.7f, 0.7f, 0 } },
    { LAYOUT_SPLIT, SUB, DC_LAYER_SPLIT_OBJ, HUD_ANY, { 38, 32, 196, 176, 511, 122, 0.8f, 0.8f, 0 } },
    { LAYOUT_SPLIT_ARENA, SUB, DC_LAYER_SPLIT_OBJ, HUD_ANY, { 60, 38, 196, 176, 529, 128, 0.8f, 0.8f, 0 } },
    { LAYOUT_SPLIT, SUB, DC_LAYER_BG2, HUD_ANY, { 38, 32, 196, 176, 511, 122, 0.8f, 0.8f, 0 } },
    { LAYOUT_SPLIT_ARENA, SUB, DC_LAYER_BG2, HUD_ANY, { 60, 38, 196, 176, 529, 128, 0.8f, 0.8f, 0 } },
};

static void add_region(int engine, int layer, const DcRegion *region, float down) {
    u8 *n = &sRegionCount[engine][layer];
    if (*n >= MAX_REGIONS) return;
    sRegions[engine][layer][*n] = *region;
    sRegions[engine][layer][(*n)++].dy += down;
}

static void add_halves(Layout layout, u32 hud) {
    int i, player;
    for (player = 0; player < 2; player++) {
        for (i = 0; i < (int)(sizeof kHalf / sizeof kHalf[0]); i++) {
            const HalfRow *row = &kHalf[i];
            int layer = row->layer != DC_LAYER_BG2 ? row->layer + player : player ? DC_LAYER_MAP2 : DC_LAYER_BG2;
            if ((row->layout && row->layout != layout) || (row->hud && !(row->hud & hud))) continue;
            add_region(row->engine, layer, &row->region, player * 240.0f);
        }
    }
}

static void make_lists(Layout layout, u32 hud) {
    int i, engine, layer;
    s32 key = (s32)(layout << 16 | hud);
    if (key == sCurrent) return;
    sCurrent = key;
    for (engine = 0; engine < 2; engine++)
        for (layer = 0; layer < LAYERS_PER_ENGINE; layer++) sRegionCount[engine][layer] = 0;
    if (layout == LAYOUT_SPLIT || layout == LAYOUT_SPLIT_ARENA) add_halves(layout, hud);
    for (i = 0; i < ROW_COUNT; i++) {
        const Row *row = &kRows[i];
        if (row->layout != layout || (row->hud && !(row->hud & hud))) continue;
        for (layer = 0; layer < LAYERS_PER_ENGINE; layer++) {
            if (row->layers >> layer & 1) add_region(row->engine, layer, &row->region, 0.0f);
        }
    }
}

const DcRegion *dc_layout_regions(int engine, int layer, int *count) {
    *count = sRegionCount[engine][layer];
    return sRegions[engine][layer];
}

int dc_layout_select(void) {
    u32 main = DISPCNT(MAIN), sub = DISPCNT(SUB);
    u32 main_planes = main >> 8 & 0x1f, sub_planes = sub >> 8 & 0x1f, hud = 0;
    Layout layout = LAYOUT_PLAIN;

    /* The main engine shows video memory: banks A and B are movie pictures. With C and D the DS
     * showed the 3D picture of the previous frame while it drew the other screen; both are part of
     * the current 3D picture here. */
    if ((main >> 16 & 3) == 2) return main >> 18 & 2 ? DC_SHOW_3D_ONLY : DC_SHOW_BITMAP;
    if (gScreenManager != NULL && gScreenManager->isActive) return DC_SHOW_3D_ONLY;

    if (main_planes == 0 && sub_planes == 1) {
        layout = LAYOUT_NOTICE;
    } else if (sub_planes & 8) {
        layout = LAYOUT_LOADING;
    } else if (MAIN_LOOP.state == 3 && gRace != NULL && gRace->cameras != NULL) {
        /* The constructor of Race clears the cameras but not the HUD, which is made before them. */
        const Hud *h = gRace->hud;
        if (h->hideCount[1] != 0) {     /* the lower part of the HUD is hidden for the results */
            layout = LAYOUT_RESULTS;
        } else {
            s32 i;
            const TrackTable *t = gTrackTable;
            layout = t->infos.entries[t->current].info.theme >= TRACK_THEME_SMBA ? LAYOUT_ARENA : LAYOUT_RACE;
            if (gRace->paused) layout = LAYOUT_PAUSED;
            else if (dc_split != NULL && dc_split->active)
                layout = layout == LAYOUT_ARENA ? LAYOUT_SPLIT_ARENA : LAYOUT_SPLIT;
            for (i = 0; i < h->elementCount; i++)
                if (h->elements[i] != NULL) hud |= h->elements[i]->mask & (HUD_RACE_TIMER | HUD_BATTLE | HUD_MISSION);
            if (!(hud & HUD_BATTLE)) hud |= HUD_NO_BATTLE;
        }
    }
    make_lists(layout, hud);
    return DC_SHOW_2D;
}

/* --- menus and messages -------------------------------------------------------------------------- */

/* Scenes whose two halves are not a card and a list. The controls picture goes on from the upper to
 * the lower screen, and the credits do too: they are shown on the lower one only. */
#define SCENE_CONTROLS 0x9a2635b2
#define SCENE_TITLE 0x44507c14
#define SCENE_BOOT_LOGOS 0x64267861
#define SCENE_CREDITS 0xca4fa5d0

typedef enum Kind { KIND_COLUMNS, KIND_CONTROLS, KIND_TITLE, KIND_BOOT, KIND_CREDITS } Kind;

/* Output rectangle of a whole DS screen: position and scale. */
typedef struct Place {
    float x, y, scale;
    u8 clip;                            /* 1 at all edges of the screen, 2 above and below only */
    float down;                         /* vertical scale when it differs, or 0 */
} Place;

static const Place kFull = { 0, 0, 2.5f, 0 };
static const Place kCard = { -8, 81.5f, 1.375f, 1 };    /* card (16..240, 36..182) at (14..322, 131..332) */
static const Place kList = { 314, 124, 1.3f, 1 };       /* list (16..240, 5..166) at (335..626, 131..340) */
static const Place kTable = { -2, 79.3f, 1.3f, 1 };       /* results: leaves a gap between its markers and the list */
static const Place kControlsUpper = { 166, 14, 1.2f, 1 };       /* picture (5..251, 40..192) at y 62 */
static const Place kControlsLower = { 166, 243.4f, 1.2f, 1 };   /* its other half */
static const Place kControlsTabs = { 320, 243.4f, 1.2f, 1 };    /* the tabs below it, to the right of the hint */
static const Place kControlsHint = { 8, 188, 1.4f, 1 };         /* up to 290 wide in Spanish */
static const Place kShade = { 0, 0, 2.5f, 0, 2.22f };      /* behind them; the button hints stay bright, as on the lower screen */
static const Place kMessage = { 64, 48, 2.0f, 1 };      /* message boxes, over everything */
static const Place kTitleLogo = { 140, -44, 1.5f, 1 };  /* above the faces of the title picture */
static const Place kBootLogos = { 153.6f, 261, 1.3f, 1 };       /* small, below the large logo */

/* Messages of a player: in the middle of the view. What is as wide as the screen (effects, black
 * bars) is stretched to the view. */
static const Place kHalfMessages[2] = { { 160, 0, 1.25f, 2 }, { 160, 240, 1.25f, 2 } };
/* The button prompt of the all-star move in the lower left corner, where the race time is now. */
static const Place kHalfPrompt[2] = { { 184, 0, 1.25f, 2 }, { 184, 240, 1.25f, 2 } };
static const Place kRacePrompt = { 0, -84, 2.5f, 0 };       /* the same with one view: above the times or mission stars */
static const Place kRaceContinue = { -215, 0, 2.5f, 0 };    /* "continue" in the flight before the race: left of the map */
static const Place kMissionContinue = { -215, -45, 2.5f, 0 };   /* the same above the mission stars */
static const Place kHalfFull[2] = { { 0, 0, 2.5f, 2, 1.25f }, { 0, 240, 2.5f, 2, 1.25f } };

#define CONTROLS_TABS_TOP 116.0f
#define FOOTER_TOP 168.0f       /* button hints on the lower screen */
#define HEADER_CENTRE 34.0f     /* title and line on the upper screen */
#define LAYER_BACKGROUND 240    /* from here on: full-screen backgrounds */
#define LAYER_MESSAGE 100       /* below: message boxes */

/* Groups that go somewhere else than their screen: keys of objects in the scene files. */
static const struct { u32 group; const Place *place; } kGroups[] = {
    { 0x14a14d8d, &kFull },     /* second row of button hints, above the bottom row */
    { 0x7d54f558, &kCard },     /* SEGA miles in the shop: racers, courses, music */
    { 0xdc374598, &kCard },
    { 0xd59fdd99, &kCard },
    { 0xef78218e, &kTable },    /* positions after a race and in a grand prix, and the bar of the player */
    { 0x2f2a0d95, &kTable },
    { 0x03d5d701, NULL },       /* signal strength of the wireless link, upper and lower screen */
    { 0xc2072951, NULL },
};

/* Objects of the race HUD scene that move out of the way of times, stars and map. */
#define OBJECT_CONTINUE 0x9bcb8d2b
#define OBJECT_STAR_PROMPT_1 0xcbcd81d2     /* one for each controls setting */
#define OBJECT_STAR_PROMPT_2 0x89d577e9
#define OBJECT_CLOCK 0xc60fe87a

static u32 sObject;             /* key of the outermost object that is drawn */
static u8 sList;                /* 0 lower screen, 1 upper screen */
static u8 sMerged;             /* 0 one screen, MERGED both, HALF or HALF + 1 the view of a player */
#define MERGED 1
#define HALF 2
static u8 sListsDrawn;
static u8 sLowerBackground;     /* the lower screen has drawn a background in this frame */
static Kind sKind;
static const Place *sPlace;     /* current viewport */
static int sGroup;              /* row of kGroups for the object that is drawn, or -1 */

static BOOL scene_loaded(u32 key) {
    return UiSceneManager_IsSceneLoaded(&gUiSceneManager, key) != 0;
}

static void set_place(const Place *p) {
    if (p == sPlace) return;
    sPlace = p;
    gfx3d_set_viewport(p->x, p->y, 256.0f * p->scale, 192.0f * (p->down > 0.0f ? p->down : p->scale));
}

int dc_ui_first_list(void) {
    if (scene_loaded(SCENE_TITLE)) sKind = KIND_TITLE;
    else if (scene_loaded(SCENE_BOOT_LOGOS)) sKind = KIND_BOOT;
    else if (scene_loaded(SCENE_CREDITS)) sKind = KIND_CREDITS;
    else if (scene_loaded(SCENE_CONTROLS)) sKind = KIND_CONTROLS;
    else sKind = KIND_COLUMNS;
    sListsDrawn = 0;
    sLowerBackground = 0;
    return sKind == KIND_BOOT ? 1 : 0;  /* the large logo has the background there */
}

void dc_ui_begin(int list, int merged) {
    sList = (u8)list;
    sMerged = (u8)merged;
    sPlace = NULL;
    sGroup = -1;
    set_place(&kFull);
}

/* Called before an object is drawn. */
void dc_ui_object(const struct UiObject *object) {
    int i;
    sGroup = -1;
    while (object->parent != NULL) object = (const UiObject *)object->parent;   /* starts with its UiObject */
    sObject = object->mapNode.key;
    if (!sMerged) return;
    for (i = 0; i < (int)(sizeof kGroups / sizeof kGroups[0]); i++)
        if (kGroups[i].group == sObject) sGroup = i;
}

void dc_ui_begin_half(int player) {
    dc_ui_begin(1, HALF + player);
}

int dc_ui_continue(void) {
    return sMerged == MERGED && sListsDrawn != 0;
}

void dc_ui_end(void) {
    sListsDrawn++;
    set_place(&kFull);
}

/* The models are drawn after the UI; dc_ui_begin of the next frame ends this. */
void dc_ui_model_view(void) {
    set_place(sKind == KIND_COLUMNS ? &kCard : &kFull);
}

/* The UI is always nearer than 3D models (w <= 1). Backgrounds must be behind them now that both
 * share the picture, so they get a w that is farther than any model. */
s32 dc_ui_layer_scale(s32 layer, s32 scale) {
    if (sMerged != MERGED || layer < LAYER_BACKGROUND) return scale;
    return 0x1000 * 8 * (layer - 200);
}

/* The original step leaves room for 128 layers, enough for one screen. */
s32 dc_ui_layer_step(s32 layer, s32 scale) {
    s32 step = sMerged == MERGED ? 0x10 : 0x20;
    if (sMerged == MERGED && layer >= LAYER_BACKGROUND) return 0;
    return scale > step ? step : 0;
}

/* A race with one view that shows its map. */
static BOOL has_map(void) {
    s32 layout = sCurrent >> 16;
    return (layout == LAYOUT_RACE || layout == LAYOUT_ARENA) && MAIN_LOOP.state == 3 && gRace != NULL && !gRace->paused;
}

typedef struct Box { float x0, y0, x1, y1; } Box;

/* The place of a quad in the menus, NULL to hide it. box: DS pixels. */
static const Place *choose(const Box *b, s32 layer) {
    float w = b->x1 - b->x0, h = b->y1 - b->y0, cy = (b->y0 + b->y1) * 0.5f;
    BOOL whole = w >= 250.0f && h >= 180.0f;
    if (b->x1 <= 0.0f || b->x0 >= 256.0f || b->y1 <= 0.0f || b->y0 >= 192.0f) return NULL;
    if (sGroup >= 0 && (sMerged < HALF || kGroups[sGroup].place == NULL)) {
        const Place *p = kGroups[sGroup].place;
        return sKind == KIND_CONTROLS && p == &kFull ? &kControlsHint : p;
    }
    if (!sMerged) {
        if (sObject == OBJECT_CONTINUE) return sCurrent & HUD_MISSION ? &kMissionContinue : &kRaceContinue;
        if ((sObject == OBJECT_STAR_PROMPT_1 || sObject == OBJECT_STAR_PROMPT_2) && b->x1 < 64.0f && b->y0 > 130.0f
            && (sCurrent & (HUD_RACE_TIMER | HUD_MISSION))) return &kRacePrompt;
        return &kFull;
    }
    if (sMerged >= HALF) {
        /* The black bar of a player who has finished would cut through the clock and "hurry up", which
         * only the other one needs. */
        if (w < 250.0f && (sObject == OBJECT_CLOCK || b->y0 < 20.0f) && LocalSession_GetHud(sMerged - HALF)->finished) return NULL;
        if (w >= 250.0f) return &kHalfFull[sMerged - HALF];
        return b->x1 < 64.0f && b->y0 > 130.0f ? &kHalfPrompt[sMerged - HALF] : &kHalfMessages[sMerged - HALF];
    }
    if (sList == 0) {
        if (layer >= LAYER_BACKGROUND || whole) {
            if (sKind == KIND_BOOT) return NULL;
            sLowerBackground = 1;
            return &kFull;
        }
        if (layer < LAYER_MESSAGE) return w >= 250.0f ? &kFull : &kMessage;
        if (sKind == KIND_BOOT) return &kBootLogos;
        if (sKind == KIND_TITLE || sKind == KIND_CREDITS) return &kFull;
        if (b->y0 >= FOOTER_TOP && h <= 24.0f) return &kFull;
        if (sKind == KIND_CONTROLS) return cy >= CONTROLS_TABS_TOP ? &kControlsTabs : &kControlsLower;
        return &kList;
    }
    if (layer >= LAYER_BACKGROUND) return sLowerBackground ? NULL : &kFull;
    if (whole && layer >= LAYER_MESSAGE && sLowerBackground) return NULL;
    if (whole) return layer < LAYER_MESSAGE && sKind == KIND_COLUMNS ? &kShade : &kFull;
    if (sKind == KIND_TITLE) return cy < 170.0f ? &kTitleLogo : &kFull;
    if (sKind == KIND_CREDITS) return layer < LAYER_MESSAGE ? &kFull : NULL;
    if (sKind == KIND_BOOT) return &kFull;
    if (cy < HEADER_CENTRE && h <= 32.0f) return &kFull;
    if (layer < LAYER_MESSAGE) return &kMessage;
    return sKind == KIND_CONTROLS ? &kControlsUpper : &kCard;
}

#define TO_PIXELS (1.0f / 16.0f)        /* vertices: 1.0 (0x1000) = 256 pixels */

static void grow(Box *b, s16 x, s16 y) {
    float fx = x * TO_PIXELS, fy = y * TO_PIXELS;
    if (fx < b->x0) b->x0 = fx;
    if (fx > b->x1) b->x1 = fx;
    if (fy < b->y0) b->y0 = fy;
    if (fy > b->y1) b->y1 = fy;
}

#define EMPTY_BOX { 1e6f, 1e6f, -1e6f, -1e6f }

/* Moves the corners of an upright quad that lie outside [0, limit] to the edge of the screen, and
 * their texture coordinates with them. axis: 0 x, 1 y. */
static void cut_axis(UnkStruct_020691d8 *v, int axis, s32 limit) {
    UnkStruct_020691d8 in[4];
    int i;
    for (i = 0; i < 4; i++) in[i] = v[i];
    for (i = 0; i < 4; i++) {
        s32 at = (s16)(axis ? in[i].y : in[i].x), edge = at < 0 ? 0 : at > limit ? limit : at;
        const UnkStruct_020691d8 *other;
        s32 far_at, s, t;
        if (edge == at) continue;
        /* The neighbour at the other end of the same side. */
        other = &in[(i + 1) & 3];
        if ((axis ? other->x != in[i].x : other->y != in[i].y)) other = &in[(i + 3) & 3];
        far_at = (s16)(axis ? other->y : other->x);
        if (far_at == at) continue;
        s = (s16)in[i].tex;
        t = (s16)(in[i].tex >> 16);
        s += ((s16)other->tex - s) * (edge - at) / (far_at - at);
        t += ((s16)(other->tex >> 16) - t) * (edge - at) / (far_at - at);
        v[i].tex = (u32)(s & 0xffff) | (u32)t << 16;
        if (axis) v[i].y = (u16)edge;
        else v[i].x = (u16)edge;
    }
}

/* Two sides are horizontal and two vertical. */
static BOOL is_upright(const UnkStruct_020691d8 *v) {
    return (v[0].x == v[1].x && v[1].y == v[2].y && v[2].x == v[3].x && v[3].y == v[0].y)
        || (v[0].y == v[1].y && v[1].x == v[2].x && v[2].y == v[3].y && v[3].x == v[0].x);
}

UnkStruct_020691d8 *dc_ui_place(UnkStruct_020691d8 *v, UnkStruct_020691d8 *tmp) {
    Box box = EMPTY_BOX;
    const Place *p;
    int i;
    if (!sMerged && !has_map()) return v;
    for (i = 0; i < 4; i++) grow(&box, (s16)v[i].x, (s16)v[i].y);
    p = choose(&box, sUiRenderState.currentLayer);
    if (p == NULL) return NULL;
    set_place(p);
    if (!p->clip || (((box.x0 >= 0.0f && box.x1 <= 256.0f) || p->clip == 2) && box.y0 >= 0.0f && box.y1 <= 192.0f)
        || !is_upright(v)) return v;
    for (i = 0; i < 4; i++) tmp[i] = v[i];
    if (p->clip == 1) cut_axis(tmp, 0, 0x1000);
    cut_axis(tmp, 1, 0xc00);
    return tmp;
}

int dc_ui_place_list(const u32 *words, u32 count) {
    Box box = EMPTY_BOX;
    const Place *p;
    u32 i = 0;
    if (!sMerged && !has_map()) return 1;
    /* Recorded by UiDevice_DrawQuad: one command per word, followed by its parameters. */
    while (i < count) {
        u32 op = words[i++];
        if (op == 0x23 || op == 0x25) grow(&box, (s16)words[i], (s16)(words[i] >> 16));
        i += op == 0x23 ? 2 : op == 0x41 ? 0 : 1;
    }
    if (box.x0 > box.x1) return 1;      /* no vertices */
    p = choose(&box, sUiRenderState.currentLayer);
    if (p == NULL) return 0;
    set_place(p);
    return 1;
}
