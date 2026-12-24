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
 * moves is above the timers, and the map is below the pause menu. After the race the lap times take
 * the place of the timers. Everything to be read keeps 24 pixels to the sides of the picture and 20
 * to its top and bottom; test/ui_check_hud.py checks that and that nothing is cut or open.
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
#include "engine/Graphics/Ui/UiText.h"
#include "engine/Graphics/Ui/types.h"
#include "game/HUD/Hud.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/ScreenManager.h"
#include "game/Race/Race.h"
#include "game/Race/GameMode.h"
#include "game/Save/GameData.h"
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
    LAYOUT_SPLIT,       /* two views */
    LAYOUT_SPLIT_ARENA,
    LAYOUT_PAUSED       /* nothing of the HUD may lie over the pause menu and its question */
} Layout;

/* Elements of the lower screen; the numbers are the types of Hud_AddElement. */
#define HUD_RACE_TIMER (1 << 2)
#define HUD_BATTLE (1 << 3)
#define HUD_MISSION (1 << 4)
#define HUD_RACERS 8                    /* bits from here on: number of racers in a battle */

typedef struct Row {
    u8 layout, engine;
    u8 layers;                          /* bit per DC_LAYER_* */
    DcRegion region;
} Row;

#define L(layer) (1 << DC_LAYER_##layer)
#define L_ALL 0x1f
#define FULL_SCREEN { 0, 0, 256, 192, 0, 0, 2.5f, 2.5f }

static const Row kRows[] = {
    { LAYOUT_PLAIN, MAIN, L_ALL, FULL_SCREEN },

    { LAYOUT_NOTICE, SUB, L(BG0), FULL_SCREEN },

    /* White page with the logo in its middle, where the main screen has the loading text. The page
     * colour fills the picture and the logo moves up. */
    { LAYOUT_LOADING, SUB, L(BG3), { 0, 0, 8, 8, 0, 0, 80, 60 } },
    { LAYOUT_LOADING, SUB, L(BG3), { 40, 56, 216, 136, 144, 8, 2, 2 } },
    { LAYOUT_LOADING, MAIN, L_ALL, FULL_SCREEN },

    { LAYOUT_RACE, MAIN, L_ALL, FULL_SCREEN },
    { LAYOUT_ARENA, MAIN, L_ALL, FULL_SCREEN },
    { LAYOUT_RESULTS, MAIN, L_ALL, FULL_SCREEN },
};

#define ROW_COUNT ((int)(sizeof kRows / sizeof kRows[0]))
#define LAYERS_PER_ENGINE DC_LAYER_COUNT

/* One list per layer: long ones for the three sprite layers of the lower screen, which hold the panels of a
 * race. The size of the whole matters: what lies behind it, with the heap, has a good place in the data cache. */
#define SHORT_LIST 3
#define LONG_LIST 19
#define FIRST_LONG (LAYERS_PER_ENGINE + DC_LAYER_OBJ)   /* SUB: DC_LAYER_OBJ, the two of DC_LAYER_SPLIT_OBJ */
static DcRegion sRegions[(2 * LAYERS_PER_ENGINE - 3) * SHORT_LIST + 3 * LONG_LIST];

static BOOL is_long(int i) { return i >= FIRST_LONG && i < FIRST_LONG + 3; }

static u8 sRegionCount[2][LAYERS_PER_ENGINE], sFirst[2][LAYERS_PER_ENGINE];   /* its length, its place in sRegions */
static s32 sCurrent = -1;               /* layout and elements the lists were made for */

static void add_region(int engine, int layer, const DcRegion *region) {
    u8 *n = &sRegionCount[engine][layer];
    if (*n < (is_long(engine * LAYERS_PER_ENGINE + layer) ? LONG_LIST : SHORT_LIST)) sRegions[sFirst[engine][layer] + (*n)++] = *region;
}

/* --- HUD of a race ---
 *
 * Television sets hide the rim of the picture: what has to be read keeps these distances. One view
 * and two views have the same elements in the same corners, two views at a smaller scale: item at
 * the top left, position and lap at the top right, times or mission stars at the bottom left, map at
 * the bottom right, health in a battle above the map.
 *
 * All panels are made of the frame of the race times, a bar of 252 x 24 pixels at (2, 5) with four
 * cells: x 2..42 a label, ..127 digits, ..158 a label, ..254 digits. A panel takes its left end, as
 * much of the middle as it needs and its right end; the pieces meet where the checker of the
 * background goes on. The game loads this frame for mission stars and health too (HudMissionPanel,
 * HudBattleHealth), where the original has bars that are open on the sides of the next screen edge. */
#define SAFE_LEFT 24.0f
#define SAFE_RIGHT 616.0f
#define SAFE_TOP 20.0f
#define SAFE_BOTTOM 20.0f               /* distance */

#define BAR_X 2.0f                      /* the frame on the lower screen */
#define BAR_Y 5.0f
#define BAR_H 24.0f
#define BAR_RIGHT 254.0f
#define BAR_CUT 113.0f                  /* the left piece ends here, at a light square of the checker */

typedef struct HudPlace {
    int player;                         /* -1: one view */
    float bottom;                       /* of the view */
    float panel, map;                   /* scales */
    float gap;                          /* between two panels */
    float view;                         /* scale of the messages: 192 lines are the view */
} HudPlace;

/* The black bars of a player who has finished, in lines of the DS screen, as the last picture had
 * them. The panels stand above them, not half on the bar. */
#define NO_BAR 192
static u8 sBarNow[2] = { NO_BAR, NO_BAR }, sBar[2] = { NO_BAR, NO_BAR };

static int obj_layer(const HudPlace *p) { return p->player < 0 ? DC_LAYER_OBJ : DC_LAYER_SPLIT_OBJ + p->player; }

/* A rectangle of the lower screen, its corner at x, y of the picture. */
static void add_piece(const HudPlace *p, u32 pick, float x0, float y0, float x1, float y1, float x, float y, float sx, float sy) {
    DcRegion r = { x0, y0, x1, y1, x, y, sx, sy, .pick = pick };
    add_region(SUB, obj_layer(p), &r);
}

/* The sprites with their centre in x0..x1, y0..y1, so that the point at_x, at_y comes to x, y. */
static void add_whole(const HudPlace *p, u32 pick, float x0, float y0, float x1, float y1,
                      float at_x, float at_y, float x, float y, float s) {
    DcRegion r = { x0, y0, x1, y1, x - (at_x - x0) * s, y - (at_y - y0) * s, s, s, .pick = pick, .whole = 1 };
    add_region(SUB, obj_layer(p), &r);
}

/* A frame of one line at y. right: where its right piece begins on the bar, at a light square. */
static void add_bar(const HudPlace *p, float y, float right) {
    float s = p->panel;
    add_piece(p, DC_PICK_FRAME, BAR_X, BAR_Y, BAR_CUT, BAR_Y + BAR_H, SAFE_LEFT, y, s, s);
    add_piece(p, DC_PICK_FRAME, right, BAR_Y, BAR_RIGHT, BAR_Y + BAR_H, SAFE_LEFT + (BAR_CUT - BAR_X) * s, y, s, s);
}

/* The labels and digits of the two times stand 125 pixels apart. The right piece begins 3 pixels inside
 * a light square: the digits then have as much room on the right as on the left. */
#define BEST_X 125.0f
#define TIME_CUT 244.0f

static void add_times(const HudPlace *p) {
    float s = p->panel, best = p->bottom - BAR_H * s, time = best - p->gap - BAR_H * s;
    add_bar(p, time, TIME_CUT);
    add_bar(p, best, TIME_CUT);
    add_whole(p, DC_PICK_TEXT, 0, 0, 126, 30, BAR_X, BAR_Y, SAFE_LEFT, time, s);
    add_whole(p, DC_PICK_TEXT, 126, 0, 256, 30, BAR_X + BEST_X, BAR_Y, SAFE_LEFT, best, s);
}

/* Ten stars, x 51..190, in the middle of a cell that is longer than that of a time. */
static void add_stars(const HudPlace *p) {
    float s = p->panel, y = p->bottom - BAR_H * s;
    add_bar(p, y, 177.0f);
    add_whole(p, DC_PICK_TEXT, 0, 0, 48, 30, BAR_X + 3, BAR_Y - 1, SAFE_LEFT, y, s);
    add_whole(p, DC_PICK_TEXT, 48, 0, 256, 30, BAR_X + 7, BAR_Y, SAFE_LEFT, y, s);
}

/* Health in a battle: the original has the faces one below the other over the whole height of the
 * screen (see HudBattleHealth_ctor for their places). They move together in a frame of 42 pixels. */
#define FACES_STEP 28.0f
#define FACES_W 42.0f
#define FACES_TOP_CUT 9.0f              /* end of the upper edge of the frame, lower edge from here */
#define FACES_BOTTOM_CUT 23.0f

static void add_faces(const HudPlace *p, int count) {
    float s = p->panel, x = SAFE_RIGHT - FACES_W * s, y = SAFE_TOP, step = count < 6 ? FACES_STEP : 24.0f;
    float inner = step * count, first = count == 6 ? 24.0f : 84.0f - 10.0f * count, every = count == 6 ? 29.0f : 82.0f - 9.0f * count;
    float middle = y + (FACES_TOP_CUT - BAR_Y) * s, below = middle + inner * s;
    int i;
    add_piece(p, DC_PICK_FRAME, BAR_X, BAR_Y, 28, FACES_TOP_CUT, x, y, s, s);
    add_piece(p, DC_PICK_FRAME, 238, BAR_Y, BAR_RIGHT, FACES_TOP_CUT, x + 26 * s, y, s, s);
    add_piece(p, DC_PICK_FRAME, BAR_X, 13, 7, 19, x, middle, s, s * inner / 6.0f);
    add_piece(p, DC_PICK_FRAME, 249, 13, BAR_RIGHT, 19, x + 37 * s, middle, s, s * inner / 6.0f);
    add_piece(p, DC_PICK_FRAME, BAR_X, FACES_BOTTOM_CUT, 28, BAR_Y + BAR_H, x, below, s, s);
    add_piece(p, DC_PICK_FRAME, 238, FACES_BOTTOM_CUT, BAR_RIGHT, BAR_Y + BAR_H, x + 26 * s, below, s, s);
    /* four squares of 8 pixels side by side; the strip of the original has three whole ones and a half */
    add_piece(p, DC_PICK_CHECKER, 219, 41, 243, 41 + inner, x + 5 * s, middle, s, s);
    add_piece(p, DC_PICK_CHECKER, 227, 41, 235, 41 + inner, x + 29 * s, middle, s, s);
    for (i = 0; i < count; i++) {
        float at = first + every * i;
        add_whole(p, DC_PICK_FACES, 0, at - every * 0.5f, 48, at + every * 0.5f, 24, at, x + 21 * s, middle + (i + 0.5f) * step * s, s);
    }
}

/* The whole map with its lower right corner at (200, 176), see minimap.c, and room around it for the
 * icons; that of an arena is a card at (69..184, 50..166) with the icons inside. */
static void add_map(const HudPlace *p, BOOL arena) {
    float s = p->map, right = arena ? 184.0f : 200.0f, bottom = arena ? 166.0f : 176.0f, room = arena ? 0.0f : 16.0f;
    float x = SAFE_RIGHT - room * s, y = p->bottom - room * s;
    DcRegion r = { right - 140, bottom - 140, right + 8, bottom + 8, x - 140 * s, y - 140 * s, s, s };
    add_region(SUB, p->player == 1 ? DC_LAYER_MAP2 : DC_LAYER_BG2, &r);
    add_whole(p, DC_PICK_MAP, 0, 0, 256, 192, right, bottom, x, y, s);
}

static const HudPlace kPlaces[3] = {
    { -1, 480.0f - SAFE_BOTTOM, 1.5f, 1.3f, 6.0f, 2.5f },
    { 0, 240.0f - SAFE_BOTTOM, 1.25f, 0.8f, 5.0f, 1.25f },
    { 1, 480.0f - SAFE_BOTTOM, 1.25f, 0.8f, 5.0f, 1.25f },
};

/* The place of a view, above the black bar if there is one. */
static HudPlace hud_place(int i) {
    HudPlace p = kPlaces[i];
    int bar = sBar[i > 0 ? i - 1 : 0];
    if (bar < NO_BAR) {
        float bottom = (i == 2 ? 240.0f : 0.0f) + bar * p.view - (i > 0 ? 8.0f : 12.0f);
        if (bottom < p.bottom) p.bottom = bottom;
    }
    return p;
}

/* The lap time table after a race: the total and up to five laps, each in the frame of the race times
 * and in the same corner. The lines of the original are 28 pixels apart, which is a frame and a gap;
 * its digits and labels stand 114 and 10 pixels to the right of those of the race times and 10 (labels
 * 9) below them. */
static void add_lap_table(int laps) {
    HudPlace p = hud_place(0);
    float s = p.panel, step = 28.0f * s, top = 480.0f - 51.0f - 12.0f - BAR_H * s - step * laps;
    int i;
    for (i = 0; i <= laps; i++) add_bar(&p, top + step * i, TIME_CUT);
    add_whole(&p, DC_PICK_TEXT, 0, 0, 100, 192, BAR_X + 10, BAR_Y + 9, SAFE_LEFT, top, s);
    add_whole(&p, DC_PICK_TEXT, 100, 0, 256, 192, BAR_X + 114, BAR_Y + 10, SAFE_LEFT, top, s);
}

static void add_hud(Layout layout, u32 hud) {
    BOOL split = layout == LAYOUT_SPLIT || layout == LAYOUT_SPLIT_ARENA;
    int i;
    for (i = split ? 1 : 0; i < (split ? 3 : 1); i++) {
        HudPlace place = hud_place(i);
        const HudPlace *p = &place;
        if (hud & HUD_RACE_TIMER) add_times(p);
        if (hud & HUD_MISSION) add_stars(p);
        if (hud & HUD_BATTLE) add_faces(p, (int)(hud >> HUD_RACERS));
        add_map(p, layout == LAYOUT_ARENA || layout == LAYOUT_SPLIT_ARENA);
        if (split) {
            /* The sprites of the upper screen: item, position and lap. */
            float top = p->player * 240.0f;
            DcRegion effect = { 0, 0, 256, 192, 0, top, 2.5f, 1.25f };
            DcRegion item = { 0, 0, 128, 192, 9, top + 8, 1.5f, 1.5f }, lap = { 128, 0, 256, 192, 439, top - 2, 1.5f, 1.5f };
            add_region(MAIN, DC_LAYER_SPLIT_EFFECT + p->player, &effect);
            if (sBar[p->player] < NO_BAR) continue;     /* as with one view after the finish */
            add_region(MAIN, DC_LAYER_SPLIT_OBJ + p->player, &item);
            add_region(MAIN, DC_LAYER_SPLIT_OBJ + p->player, &lap);
        }
    }
}

int dc_layout_is_race(void) {
    s32 layout = sCurrent >> 16;
    return layout >= LAYOUT_RACE && layout != LAYOUT_RESULTS && layout != LAYOUT_PAUSED;
}

int dc_layout_page(void) {
    s32 layout = sCurrent >> 16;
    return layout == LAYOUT_RESULTS ? DC_PAGE_TIMES : layout == LAYOUT_PAUSED ? DC_PAGE_PAUSE
         : layout == LAYOUT_SPLIT || layout == LAYOUT_SPLIT_ARENA ? DC_PAGE_SPLIT : DC_PAGE_HUD;
}

u32 dc_layout_kind(int engine, int x, int y, int w, int h) {
    float cx = x + w * 0.5f, cy = y + h * 0.5f;
    BOOL table = sCurrent >> 16 == LAYOUT_RESULTS;
    if (engine != SUB || (!table && !dc_layout_is_race())) return DC_PICK_ALL;
    if ((y == 5 && h == 16) || (y == 21 && h == 8)) return DC_PICK_FRAME;
    if (table) return h == 8 ? DC_PICK_RULE : DC_PICK_TEXT;
    if (cy < 28.0f) return DC_PICK_TEXT;
    if (sCurrent & HUD_BATTLE) {
        if (cx < 48.0f) return DC_PICK_FACES;
        if (cx >= 217.0f) return DC_PICK_CHECKER;
    }
    return DC_PICK_MAP;
}

/* Only when something has changed; not a part of dc_layout_select, which runs in every picture and has
 * a fixed room (hot_functions.txt). */
static void __attribute__((noinline)) make_lists(Layout layout, u32 hud) {
    int i, engine, layer, first = 0;
    sCurrent = (s32)(layout << 16 | hud);
    for (i = 0; i < 2; i++) sBar[i] = sBarNow[i];
    for (engine = 0; engine < 2; engine++)
        for (layer = 0; layer < LAYERS_PER_ENGINE; layer++) {
            sRegionCount[engine][layer] = 0;
            sFirst[engine][layer] = (u8)first;
            first += is_long(engine * LAYERS_PER_ENGINE + layer) ? LONG_LIST : SHORT_LIST;
        }
    if (layout == LAYOUT_RACE || layout == LAYOUT_ARENA || layout == LAYOUT_SPLIT || layout == LAYOUT_SPLIT_ARENA)
        add_hud(layout, hud);
    if (layout == LAYOUT_RESULTS) add_lap_table((int)(hud >> HUD_RACERS));
    for (i = 0; i < ROW_COUNT; i++) {
        const Row *row = &kRows[i];
        if (row->layout != layout) continue;
        for (layer = 0; layer < LAYERS_PER_ENGINE; layer++) {
            if (row->layers >> layer & 1) add_region(row->engine, layer, &row->region);
        }
    }
}

const DcRegion *dc_layout_regions(int engine, int layer, int *count) {
    *count = sRegionCount[engine][layer];
    return &sRegions[sFirst[engine][layer]];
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
            s32 laps = gGameData->raceSetup.lapCount;
            layout = LAYOUT_RESULTS;
            hud = (u32)(laps < 0 ? 0 : laps > 5 ? 5 : laps) << HUD_RACERS;
        } else {
            s32 i;
            const TrackTable *t = gTrackTable;
            layout = t->infos.entries[t->current].info.theme >= TRACK_THEME_SMBA ? LAYOUT_ARENA : LAYOUT_RACE;
            if (gRace->paused) layout = LAYOUT_PAUSED;
            else if (dc_split != NULL && dc_split->active)
                layout = layout == LAYOUT_ARENA ? LAYOUT_SPLIT_ARENA : LAYOUT_SPLIT;
            for (i = 0; i < h->elementCount; i++)
                if (h->elements[i] != NULL) hud |= h->elements[i]->mask & (HUD_RACE_TIMER | HUD_BATTLE | HUD_MISSION);
            if (hud & HUD_BATTLE) hud |= (u32)gRace->racerCount << HUD_RACERS;
        }
    }
    if ((s32)(layout << 16 | hud) != sCurrent || sBar[0] != sBarNow[0] || sBar[1] != sBarNow[1]) make_lists(layout, hud);
    sBarNow[0] = sBarNow[1] = NO_BAR;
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
static const Place kRacePrompt = { 9, -103, 2.5f, 0 };       /* the same with one view: above the times or mission stars */
/* "Continue" is in the middle of the picture in all languages, see dc_ui_object: in the flight before a race
 * beside the times, in that before a mission above the stars, after the finish inside the black bar. */
static Place sRaceContinue = { -225, -16, 2.5f, 0 }, sMissionContinue = { -225, -52, 2.5f, 0 }, sBarContinue = { -225, -7, 2.5f, 0 };
static const Place kRaceClock = { 0, 15, 2.5f, 0 };         /* inside the part of the picture that a television shows */
static const Place kHalfClock[2] = { { 160, 17, 1.25f, 0 }, { 160, 257, 1.25f, 0 } };
static const Place kRaceMessage = { -10, 6, 2.5f, 0 };      /* "hurry up" and "wrong way", in the middle between item and position */
static const Place kHalfMessage[2] = { { 160, 15, 1.25f, 0 }, { 160, 255, 1.25f, 0 } };
static const Place kRaceSigns = { 0, -20, 2.5f, 0 };        /* cars and missiles behind the player */
static const Place kHalfSigns[2] = { { 160, -20, 1.25f, 0 }, { 160, 220, 1.25f, 0 } };
static const Place kPauseTitle = { 9, 8, 2.5f, 0 };         /* as the titles of the menus */
static const Place kPauseQuestion = { -15, -14, 2.5f, 0 };  /* the box is right of the middle in the original */
static const Place kPauseLine = { 7.1f, 8, 2.417f, 0, 2.5f };   /* 24..616 with its shadow */
/* Texts of the pause menu that would touch their frame, some only with their accents. */
enum { PAUSE_ROW = 1, PAUSE_QUESTION, PAUSE_QUESTION_TITLE };
static const Place kPauseText[] = { [PAUSE_ROW] = { 0, 4, 2.5f, 0 }, [PAUSE_QUESTION] = { -10, -9, 2.5f, 0 }, [PAUSE_QUESTION_TITLE] = { -9, -12, 2.5f, 0 } };
/* Black bars and flashes: a little past the edge, or a line of the scene remains there. */
static const Place kRaceFull = { -1.5f, -1.5f, 2.516f, 0 };
static const Place kHalfFull[2] = { { -1.5f, -1, 2.516f, 2, 1.2552f }, { -1.5f, 239, 2.516f, 2, 1.2604f } };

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
static u8 sPauseText;           /* row of kPauseText for the object, or 0 */
static BOOL sSign;              /* it is a warning of a car or missile behind the player */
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

/* The scenes of a race or of the pause menu. */
static BOOL in_race(void) {
    s32 layout = sCurrent >> 16;
    return layout >= LAYOUT_RACE && MAIN_LOOP.state == 3 && gRace != NULL;
}

/* Called before an object is drawn. */
void dc_ui_object(const struct UiObject *object) {
    BOOL text = object->vtable == (void *)UiText_vtable;
    u32 key = object->mapNode.key;
    const struct UiObject *self = object;
    int i;
    sGroup = -1;
    while (object->parent != NULL) object = (const UiObject *)object->parent;   /* starts with its UiObject */
    sObject = object->mapNode.key;
    if (text) sPauseText = sObject == UI_PAUSE_PANEL_2 || sObject == UI_PAUSE_PANEL_3 ? PAUSE_ROW
                         : key == UI_POPUP_MESSAGE ? PAUSE_QUESTION : key == UI_POPUP_TITLE ? PAUSE_QUESTION_TITLE : 0;
    else sPauseText = 0;
    if (text && sObject == OBJECT_CONTINUE && !sMerged) {
        /* The text ends at 231 and the button at 249; its length depends on the language. */
        sRaceContinue.x = sMissionContinue.x = sBarContinue.x = 1.25f * UiText_GetLineWidth((void *)self) - 280.0f;
        sPlace = NULL;
    }
    sSign = sObject == UI_REAR_WARNINGS && sMerged != MERGED && in_race();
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

typedef struct Box { float x0, y0, x1, y1; } Box;

/* The place of a quad in the menus, NULL to hide it. box: DS pixels. */
static const Place *choose(const Box *b, s32 layer) {
    float w = b->x1 - b->x0, h = b->y1 - b->y0, cy = (b->y0 + b->y1) * 0.5f;
    BOOL whole = w >= 250.0f && h >= 180.0f;
    if (b->x1 <= 0.0f || b->x0 >= 256.0f || b->y1 <= 0.0f || b->y0 >= 192.0f) return NULL;
    if (sMerged != MERGED && w >= 250.0f && h < 64.0f && b->y0 > 128.0f && b->y1 >= 190.0f)
        sBarNow[sMerged >= HALF ? sMerged - HALF : 0] = (u8)b->y0;
    if (sGroup >= 0 && (sMerged < HALF || kGroups[sGroup].place == NULL)) {
        const Place *p = kGroups[sGroup].place;
        return sKind == KIND_CONTROLS && p == &kFull ? &kControlsHint : p;
    }
    if (!sMerged) {
        if (gRace->paused) {
            if (sSign) return NULL;
            if (sPauseText) return &kPauseText[sPauseText];
            if (sObject == UI_POPUP) return &kPauseQuestion;
            if (sObject != UI_PAUSE_HEADER) return &kFull;      /* the box of the tutorial has its portrait at this height */
            return h < 8.0f && w > 128.0f ? &kPauseLine : &kPauseTitle;
        }
        if (sSign) return sBar[0] < NO_BAR ? NULL : &kRaceSigns;     /* the black bar after the finish would cut them */
        if (sObject == OBJECT_CLOCK) return &kRaceClock;
        if (sObject == UI_MESSAGE_GROUP) return &kRaceMessage;
        if (sObject == OBJECT_CONTINUE) return sBar[0] < NO_BAR ? &sBarContinue : sCurrent & HUD_MISSION ? &sMissionContinue : &sRaceContinue;
        if ((sObject == OBJECT_STAR_PROMPT_1 || sObject == OBJECT_STAR_PROMPT_2) && b->x1 < 64.0f && b->y0 > 130.0f
            && (sCurrent & (HUD_RACE_TIMER | HUD_MISSION))) return &kRacePrompt;
        return w >= 250.0f ? &kRaceFull : &kFull;
    }
    if (sMerged >= HALF) {
        /* The black bars of a player who has finished would cut through the clock and "hurry up", which
         * only the other one needs, and through the warning signs. */
        if (w < 250.0f && (sObject == OBJECT_CLOCK || sSign || b->y0 < 20.0f) && LocalSession_GetHud(sMerged - HALF)->finished) return NULL;
        if (w >= 250.0f) return &kHalfFull[sMerged - HALF];
        if (sSign) return &kHalfSigns[sMerged - HALF];
        if (sObject == OBJECT_CLOCK) return &kHalfClock[sMerged - HALF];
        if (sObject == UI_MESSAGE_GROUP) return &kHalfMessage[sMerged - HALF];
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
    if (!sMerged && !in_race()) return v;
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
    if (!sMerged && !in_race()) return 1;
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
