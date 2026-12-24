/* Former video memory addresses, and the placement of the two former screens on the picture.
 *
 * Game code that used to write to a fixed video memory address goes through DC_VRAM() or
 * DC_VRAM_RANGE(). Both return the main-memory copy that the 2D renderer reads and mark the
 * memory as changed, so take the pointer again for every write and do not keep it. */
#ifndef DC_VRAM_H
#define DC_VRAM_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* addr: 0x05xxxxxx palettes, 0x06xxxxxx tile, sprite and texture memory, 0x07xxxxxx sprite tables.
 * size: bytes that will be written, 0 = everything up to the end of that memory. Each background
 * and sprite palette (0x200 bytes) and each sprite table (0x400) is a memory of its own. */
void *dc_vram_ptr(u32 addr, u32 size);
void dc_vram_clear_all(void);           /* the former banks A to I, 0x06800000-0x068a3fff */
void dc_vram_clear_palettes(void);      /* 0x05000000-0x050007ff, which is four separate arrays here */

#define DC_VRAM(addr) dc_vram_ptr((u32)(addr), 0)
#define DC_VRAM_RANGE(addr, size) dc_vram_ptr((u32)(addr), (u32)(size))

/* Change stamps, for the texture caches of gfx2d.c. dc_vram_stamp grows with every write that
 * changed something; the arrays hold its value at the last change of each block. */
#define DC_BG_BLOCK 0x800
#define DC_OBJ_BLOCK 0x400
extern u32 dc_vram_stamp;
extern u32 dc_stamp_bg[2][0x80000 / DC_BG_BLOCK];
extern u32 dc_stamp_obj[2][0x40000 / DC_OBJ_BLOCK];
extern u32 dc_stamp_pal_bg[2][16];      /* per row of 16 colours */
extern u32 dc_stamp_pal_obj[2][16];
extern u16 *dc_pal_bg_ext[2];           /* 4 slots of 16 x 256 colours, NULL until first used */
extern u32 dc_stamp_pal_ext[2];

/* --- layout of the 2D layers (gfx2d_layout.c) ------------------------------------------------- */

/* Part of a DS screen (DS pixels) and where it goes: output = (dx, dy) + scale * (p - (x0, y0)). */
typedef struct DcRegion {
    float x0, y0, x1, y1;
    float dx, dy, sx, sy;
    u32 pick;                           /* DC_PICK_*: only sprites of this kind, 0 all */
    u32 whole;                          /* sprites whose centre lies in the rectangle, never cut */
} DcRegion;

/* Kinds of sprites on the lower screen of a race, told apart by their place (dc_layout_kind). A
 * panel is put together from pieces of a frame, and what stands in it is moved in one piece. */
enum { DC_PICK_ALL, DC_PICK_FRAME, DC_PICK_TEXT, DC_PICK_FACES, DC_PICK_CHECKER, DC_PICK_MAP, DC_PICK_RULE };
u32 dc_layout_kind(int engine, int x, int y, int w, int h); /* box of a sprite; 0: the layout has no kinds */

/* The last ones exist only with two views (dc_split): sprites of player 1 and 2, effects over the
 * whole view of player 1 and 2, and the map of player 2 (that of player 1 is BG2). */
enum {
    DC_LAYER_BG0, DC_LAYER_BG1, DC_LAYER_BG2, DC_LAYER_BG3, DC_LAYER_OBJ,
    DC_LAYER_SPLIT_OBJ, DC_LAYER_SPLIT_EFFECT = DC_LAYER_SPLIT_OBJ + 2, DC_LAYER_MAP2 = DC_LAYER_SPLIT_EFFECT + 2,
    DC_LAYER_COUNT
};
enum { DC_SHOW_2D, DC_SHOW_3D_ONLY, DC_SHOW_BITMAP }; /* result of dc_layout_select */

int dc_background_bounds(int engine, int bg, int out[4]); /* x0 y0 x1 y1 of what is drawn on it; 0 if unknown */
int dc_layout_select(void);             /* chooses the layout for this frame */
enum { DC_PAGE_HUD, DC_PAGE_SPLIT, DC_PAGE_TIMES, DC_PAGE_PAUSE };
int dc_layout_page(void);               /* what covers the picture of a race: HUD, lap times, pause menu */
int dc_layout_is_race(void);            /* it has times, map and so on over the 3D picture */
const DcRegion *dc_layout_regions(int engine, int layer, int *count); /* count 0: hidden */

/* A sprite table of its own, with the blend registers that go with it. */
typedef struct DcSpriteSet {
    u16 oam[512];
    u16 count;                          /* entries in use */
    u16 blend, weights;                 /* registers 50, 52 */
} DcSpriteSet;

enum { DC_SET_HUD, DC_SET_EFFECT, DC_SET_COUNT };

/* The HUDs of a race with two views, filled in by local_hud.c. */
typedef struct DcSplit {
    u8 active;
    DcSpriteSet sprites[2][2][DC_SET_COUNT];    /* engine, player */
    u32 map[2][4];                      /* registers 20..2f of the lower engine, per player */
    float fade[2];                      /* cover of a view, 0..1 */
    u8 fade_black[2];
} DcSplit;
extern DcSplit *dc_split;               /* NULL: one view */

/* --- layout of the menus and messages, which the game draws with the 3D engine ---------------- */

struct UiObject;
struct UnkStruct_020691d8;              /* UI vertex, UiDevice.h */

void dc_ui_begin(int list, int merged); /* list 0 lower, 1 upper screen; merged: both share the picture */
void dc_ui_begin_half(int player);       /* messages in the half of a player; ends with dc_ui_begin */
int dc_ui_first_list(void);             /* the list to draw first (farther away) */
void dc_ui_object(const struct UiObject *object); /* the object drawn next: some have a place of their own */
int dc_ui_continue(void);               /* second list of a frame: keep counting layers */
void dc_ui_end(void);
s32 dc_ui_layer_scale(s32 layer, s32 scale);     /* projection scale (distance) of a layer */
s32 dc_ui_layer_step(s32 layer, s32 scale);      /* how much nearer the next layer is */
/* Sets the viewport for a quad and cuts it at the edge of its screen. Returns the vertices to
 * draw, v itself or tmp, or NULL when the quad is not shown. */
struct UnkStruct_020691d8 *dc_ui_place(struct UnkStruct_020691d8 *v, struct UnkStruct_020691d8 *tmp);
int dc_ui_place_list(const u32 *words, u32 count); /* recorded quads; 0 when not shown */
void dc_ui_model_view(void);            /* viewport of the 3D models in the menus, for this frame */

#ifdef __cplusplus
}
#endif
#endif /* DC_VRAM_H */
