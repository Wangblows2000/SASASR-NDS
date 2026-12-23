/* Video memory of the two 2D engines: storage, loading functions, bank bookkeeping and the
 * display control functions of the original SDK.
 *
 * The SDK functions keep their names, arguments and register results. The registers are plain
 * memory (dc_reg) and video memory is a set of main-memory arrays that gfx2d.c turns into
 * textures. A write that does not change anything is dropped, so that reloading the same
 * graphics does not rebuild textures. The bank functions for texture memory are in gfx3d*.c. */
#include "dc_platform.h"
#include "dc_vram.h"
#include <malloc.h>
#include <string.h>

/* --- storage -------------------------------------------------------------------------------- */

u8 dc_reg[0x2000] __attribute__((aligned(32)));
u8 dc_vram_tex[0x80000] __attribute__((aligned(32)));
u8 dc_vram_texpltt[0x20000] __attribute__((aligned(32)));
__typeof__(dc_vram_bg) dc_vram_bg __attribute__((aligned(32)));
__typeof__(dc_vram_obj) dc_vram_obj __attribute__((aligned(32)));
u16 dc_pal_bg[2][256] __attribute__((aligned(32)));
u16 dc_pal_obj[2][256] __attribute__((aligned(32)));
u16 dc_oam[2][512] __attribute__((aligned(32)));
u32 dc_tex_generation;

u32 dc_vram_stamp;
u32 dc_stamp_bg[2][0x80000 / DC_BG_BLOCK];
u32 dc_stamp_obj[2][0x40000 / DC_OBJ_BLOCK];
u32 dc_stamp_pal_bg[2][16];
u32 dc_stamp_pal_obj[2][16];
u16 *dc_pal_bg_ext[2];
u32 dc_stamp_pal_ext[2];

#define EXT_PAL_BYTES 0x8000

#define REG16(a) (*(vu16 *)&dc_reg[(a) & 0x1fff])
#define REG32(a) (*(vu32 *)&dc_reg[(a) & 0x1fff])

/* --- address mapping ------------------------------------------------------------------------- */

/* One memory: its bytes, and the stamps to set when a part of it changes. */
typedef struct {
    u8 *mem;
    u32 size;
    u32 *stamps;        /* NULL: no texture depends on it (sprite tables) */
    u32 block;          /* bytes per stamp */
    bool texture;       /* belongs to the 3D engine: counts in dc_tex_generation */
} Area;

enum { A_PAL_BG, A_PAL_OBJ, A_BG, A_OBJ, A_OAM, A_PAL_EXT };

static Area area_of(int kind, int engine) {
    switch (kind) {
    case A_PAL_BG:
        return (Area){ (u8 *)dc_pal_bg[engine], sizeof dc_pal_bg[0], dc_stamp_pal_bg[engine], 32, false };
    case A_PAL_OBJ:
        return (Area){ (u8 *)dc_pal_obj[engine], sizeof dc_pal_obj[0], dc_stamp_pal_obj[engine], 32, false };
    case A_BG:
        return (Area){ dc_vram_bg[engine], sizeof dc_vram_bg[0], dc_stamp_bg[engine], DC_BG_BLOCK, false };
    case A_OBJ:
        return (Area){ dc_vram_obj[engine], sizeof dc_vram_obj[0], dc_stamp_obj[engine], DC_OBJ_BLOCK, false };
    case A_PAL_EXT:
        if (!dc_pal_bg_ext[engine]) dc_pal_bg_ext[engine] = calloc(1, EXT_PAL_BYTES);
        return (Area){ (u8 *)dc_pal_bg_ext[engine], dc_pal_bg_ext[engine] ? EXT_PAL_BYTES : 0,
                       &dc_stamp_pal_ext[engine], EXT_PAL_BYTES, false };
    default:
        return (Area){ (u8 *)dc_oam[engine], sizeof dc_oam[0], NULL, 0, false };
    }
}

static void touch(const Area *a, u32 offset, u32 size) {
    if (a->texture) dc_tex_generation++;
    if (!a->stamps || !size) return;
    dc_vram_stamp++;
    for (u32 b = offset / a->block; b <= (offset + size - 1) / a->block; b++) a->stamps[b] = dc_vram_stamp;
}

static void load(Area a, const void *src, u32 offset, u32 size) {
    if (offset >= a.size) return;
    if (size > a.size - offset) size = a.size - offset;
    u8 *dst = a.mem + offset;
    if (!size || memcmp(dst, src, size) == 0) return;
    memcpy(dst, src, size);
    touch(&a, offset, size);
}

/* The memory behind a former address; offset receives the position inside it. */
static Area find(u32 addr, u32 *offset) {
    *offset = 0;
    switch (addr >> 24) {
    case 5:
        *offset = addr & 0x1ff;
        return area_of(addr & 0x200 ? A_PAL_OBJ : A_PAL_BG, addr >> 10 & 1);
    case 7:
        *offset = addr & 0x3ff;
        return area_of(A_OAM, addr >> 10 & 1);
    case 6:
        if (addr < 0x06800000) {
            Area a = area_of(addr & 0x400000 ? A_OBJ : A_BG, addr >> 21 & 1);
            *offset = addr & 0x1fffff;
            return a;
        }
        *offset = addr - 0x06800000;
        if (*offset < 0x80000) return (Area){ dc_vram_tex, sizeof dc_vram_tex, NULL, 0, true };
        *offset -= 0x80000;         /* banks E, F, G */
        if (*offset < 0x18000) return (Area){ dc_vram_texpltt, sizeof dc_vram_texpltt, NULL, 0, true };
        *offset -= 0x18000;         /* bank H */
        if (*offset < 0x8000) return area_of(A_BG, 1);
        *offset -= 0x8000;          /* bank I */
        return area_of(A_OBJ, 1);
    }
    return (Area){ NULL, 0, NULL, 0, false };
}

void *dc_vram_ptr(u32 addr, u32 size) {
    u32 offset;
    Area a = find(addr, &offset);
    if (offset >= a.size || size > a.size - offset) {
        dbglog(DBG_ERROR, "dc_vram_ptr: no memory for %lu bytes at %08lx\n", (unsigned long)size, (unsigned long)addr);
        arch_panic("bad video memory address");
    }
    if (size == 0) size = a.size - offset;
    touch(&a, offset, size);
    return a.mem + offset;
}

static void clear(Area a) {
    memset(a.mem, 0, a.size);
    touch(&a, 0, a.size);
}

void dc_vram_clear_all(void) {
    memset(dc_vram_tex, 0, sizeof dc_vram_tex);
    memset(dc_vram_texpltt, 0, sizeof dc_vram_texpltt);
    dc_tex_generation++;
    for (int e = 0; e < 2; e++) {
        clear(area_of(A_BG, e));
        clear(area_of(A_OBJ, e));
    }
}

void dc_vram_clear_palettes(void) {
    for (int e = 0; e < 2; e++) {
        clear(area_of(A_PAL_BG, e));
        clear(area_of(A_PAL_OBJ, e));
    }
}

/* --- loading ---------------------------------------------------------------------------------- */

#define LOADER(name, kind, engine) \
    void name(const void *src, u32 offset, u32 size) { load(area_of(kind, engine), src, offset, size); }

LOADER(GX_LoadBGPltt, A_PAL_BG, 0)
LOADER(GXS_LoadBGPltt, A_PAL_BG, 1)
LOADER(GX_LoadOBJPltt, A_PAL_OBJ, 0)
LOADER(GXS_LoadOBJPltt, A_PAL_OBJ, 1)
LOADER(GX_LoadOAM, A_OAM, 0)
LOADER(GXS_LoadOAM, A_OAM, 1)
LOADER(GX_LoadOBJ, A_OBJ, 0)
LOADER(GXS_LoadOBJ, A_OBJ, 1)
LOADER(GX_LoadBGExtPltt, A_PAL_EXT, 0)
LOADER(GXS_LoadBGExtPltt, A_PAL_EXT, 1)

/* Offsets of a background's tiles and map in its engine's memory, from BGxCNT. Only the main
 * engine has the additional 64 KB steps in DISPCNT. */
static u32 bg_cnt(int engine, int bg) { return REG16(0x04000008 + engine * 0x1000 + bg * 2); }

static bool bg_is_bitmap(int engine, int bg) {
    int mode = REG32(0x04000000 + engine * 0x1000) & 7;
    return (bg_cnt(engine, bg) & 0x80) && ((bg == 2 && mode == 5) || (bg == 3 && mode >= 3 && mode <= 5));
}

static u32 char_offset(int engine, int bg) {
    u32 offset = (bg_cnt(engine, bg) >> 2 & 15) << 14;
    if (engine == 0) offset += (REG32(0x04000000) >> 24 & 7) << 16;
    return offset;
}

static u32 screen_offset(int engine, int bg) {
    u32 base = bg_cnt(engine, bg) >> 8 & 31;
    if (bg_is_bitmap(engine, bg)) return base << 14;
    base <<= 11;
    if (engine == 0) base += (REG32(0x04000000) >> 27 & 7) << 16;
    return base;
}

#define BG_LOADERS(prefix, engine, bg) \
    void prefix##_LoadBG##bg##Scr(const void *src, u32 offset, u32 size) { \
        load(area_of(A_BG, engine), src, screen_offset(engine, bg) + offset, size); } \
    void prefix##_LoadBG##bg##Char(const void *src, u32 offset, u32 size) { \
        load(area_of(A_BG, engine), src, char_offset(engine, bg) + offset, size); }

BG_LOADERS(GX, 0, 0)
BG_LOADERS(GX, 0, 1)
BG_LOADERS(GX, 0, 2)
BG_LOADERS(GX, 0, 3)
BG_LOADERS(GXS, 1, 0)
BG_LOADERS(GXS, 1, 1)
BG_LOADERS(GXS, 1, 2)
BG_LOADERS(GXS, 1, 3)

/* The caller fills the memory directly, so these mark it as changed. */
#define BG_POINTERS(prefix, engine, bg) \
    void *prefix##_GetBG##bg##ScrPtr(void) { \
        return dc_vram_ptr((engine ? 0x06200000 : 0x06000000) + screen_offset(engine, bg), 0); } \
    void *prefix##_GetBG##bg##CharPtr(void) { \
        return dc_vram_ptr((engine ? 0x06200000 : 0x06000000) + char_offset(engine, bg), 0); }

BG_POINTERS(G2, 0, 0)
BG_POINTERS(G2, 0, 1)
BG_POINTERS(G2, 0, 2)
BG_POINTERS(G2, 0, 3)
BG_POINTERS(G2S, 1, 0)
BG_POINTERS(G2S, 1, 1)
BG_POINTERS(G2S, 1, 2)
BG_POINTERS(G2S, 1, 3)

/* --- banks ------------------------------------------------------------------------------------- */

/* Every use has its own memory here, so a bank number only decides how much of it is available
 * and whether extended palettes are on. */
enum { B_LCDC, B_BG, B_OBJ, B_BG_EXT, B_OBJ_EXT, B_SUB_BG, B_SUB_OBJ, B_SUB_BG_EXT, B_SUB_OBJ_EXT, B_COUNT };
static u16 sBanks[B_COUNT];

static void set_bank(int use, u32 mask) {
    sBanks[B_LCDC] = (sBanks[B_LCDC] | sBanks[use]) & ~mask;
    sBanks[use] = mask;
}

static u32 reset_bank(int use) {
    u32 mask = sBanks[use];
    sBanks[use] = 0;
    sBanks[B_LCDC] |= mask;
    return mask;
}

static u32 bank_size(u32 mask) {
    static const u32 kSizes[9] = { 0x20000, 0x20000, 0x20000, 0x20000, 0x10000, 0x4000, 0x4000, 0x8000, 0x4000 };
    u32 size = 0;
    for (int i = 0; i < 9; i++)
        if (mask >> i & 1) size += kSizes[i];
    return size;
}

/* Bits 30 and 31 of DISPCNT switch the extended palettes. */
static void ext_palette(int use, u32 mask, u32 reg, u32 bit) {
    set_bank(use, mask);
    if (mask) REG32(reg) |= bit;
    else REG32(reg) &= ~bit;
}

static u32 ext_palette_off(int use, u32 reg, u32 bit) {
    REG32(reg) &= ~bit;
    return reset_bank(use);
}

void GX_SetBankForLCDC(u32 mask) { sBanks[B_LCDC] |= mask; }
u32 GX_DisableBankForLCDC(void) { u32 m = sBanks[B_LCDC]; sBanks[B_LCDC] = 0; return m; }

void GX_SetBankForBG(u32 mask) { set_bank(B_BG, mask); }
void GX_SetBankForOBJ(u32 mask) { set_bank(B_OBJ, mask); }
void GX_SetBankForSubBG(u32 mask) { set_bank(B_SUB_BG, mask); }
void GX_SetBankForSubOBJ(u32 mask) { set_bank(B_SUB_OBJ, mask); }
void GX_SetBankForBGExtPltt(u32 mask) { ext_palette(B_BG_EXT, mask, 0x04000000, 0x40000000); }
void GX_SetBankForOBJExtPltt(u32 mask) { ext_palette(B_OBJ_EXT, mask, 0x04000000, 0x80000000); }
void GX_SetBankForSubBGExtPltt(u32 mask) { ext_palette(B_SUB_BG_EXT, mask, 0x04001000, 0x40000000); }
void GX_SetBankForSubOBJExtPltt(u32 mask) { ext_palette(B_SUB_OBJ_EXT, mask, 0x04001000, 0x80000000); }

u32 GX_ResetBankForBG(void) { return reset_bank(B_BG); }
u32 GX_ResetBankForOBJ(void) { return reset_bank(B_OBJ); }
u32 GX_ResetBankForSubBG(void) { return reset_bank(B_SUB_BG); }
u32 GX_ResetBankForSubOBJ(void) { return reset_bank(B_SUB_OBJ); }
u32 GX_ResetBankForBGExtPltt(void) { return ext_palette_off(B_BG_EXT, 0x04000000, 0x40000000); }
u32 GX_ResetBankForOBJExtPltt(void) { return ext_palette_off(B_OBJ_EXT, 0x04000000, 0x80000000); }
u32 GX_ResetBankForSubBGExtPltt(void) { return ext_palette_off(B_SUB_BG_EXT, 0x04001000, 0x40000000); }
u32 GX_ResetBankForSubOBJExtPltt(void) { return ext_palette_off(B_SUB_OBJ_EXT, 0x04001000, 0x80000000); }

u32 GX_GetBankForBGExtPltt(void) { return sBanks[B_BG_EXT]; }

/* The managers must not hand out more than the array holds. */
static u32 usable(u32 mask, u32 limit) {
    u32 size = bank_size(mask);
    return size < limit ? size : limit;
}
u32 GX_GetSizeOfBG(void) { return usable(sBanks[B_BG], sizeof dc_vram_bg[0]); }
u32 GX_GetSizeOfOBJ(void) { return usable(sBanks[B_OBJ], sizeof dc_vram_obj[0]); }
u32 GX_GetSizeOfSubBG(void) { return usable(sBanks[B_SUB_BG], sizeof dc_vram_bg[1]); }
u32 GX_GetSizeOfSubOBJ(void) { return usable(sBanks[B_SUB_OBJ], sizeof dc_vram_obj[1]); }

/* On the DS a palette bank had to be unmapped while it was written. */
static u32 sSavedExt[2];
void GX_BeginLoadBGExtPltt(void) { sSavedExt[0] = GX_ResetBankForBGExtPltt(); }
void GX_EndLoadBGExtPltt(void) { GX_SetBankForBGExtPltt(sSavedExt[0]); sSavedExt[0] = 0; }
void GXS_BeginLoadBGExtPltt(void) { sSavedExt[1] = GX_ResetBankForSubBGExtPltt(); }
void GXS_EndLoadBGExtPltt(void) { GX_SetBankForSubBGExtPltt(sSavedExt[1]); sSavedExt[1] = 0; }

/* --- display control ----------------------------------------------------------------------------- */

static u16 sIsDispOn = 1;       /* same start values as the original program */
static u16 sDispMode;

void GX_Init(void) {
    REG16(0x04000304) = REG16(0x04000304) | 0x8000 | 0x20e | 1;
    memset(sBanks, 0, sizeof sBanks);
    REG16(0x04000004) = 0;
    REG16(0x04000006) = 0xc2;   /* VCOUNT: the vertical blank handler waits for line 0xc2 */
    REG32(0x04000000) = 0;
    memset(&dc_reg[0x0008], 0, 0x60);
    REG16(0x0400006c) = 0;
    memset(&dc_reg[0x1000], 0, 0x70);
    for (u32 engine = 0; engine < 0x2000; engine += 0x1000)
        for (u32 bg = 0x20; bg <= 0x30; bg += 0x10) {
            REG16(0x04000000 + engine + bg) = 0x100;
            REG16(0x04000006 + engine + bg) = 0x100;
        }
}

u32 GX_VBlankIntr(BOOL on) {
    u32 old = REG16(0x04000004) & 8;
    if (on) REG16(0x04000004) |= 8;
    else REG16(0x04000004) &= ~8;
    return old;
}

void GX_DispOff(void) {
    u32 cnt = REG32(0x04000000);
    sIsDispOn = 0;
    sDispMode = cnt >> 16 & 3;
    REG32(0x04000000) = cnt & ~0x30000;
}

void GX_DispOn(void) {
    u32 cnt = REG32(0x04000000);
    sIsDispOn = 1;
    if (sDispMode) cnt = (cnt & ~0x30000) | (u32)sDispMode << 16;
    else cnt |= 0x10000;
    REG32(0x04000000) = cnt;
}

void GX_SetGraphicsMode(u32 mode, u32 bg, u32 dim) {
    sDispMode = mode;
    REG32(0x04000000) = (REG32(0x04000000) & 0xfff0fff0) | (sIsDispOn ? mode << 16 : 0) | bg | dim << 3;
    if (mode == 0) sIsDispOn = 0;
}

void GXS_SetGraphicsMode(u32 bg) { REG32(0x04001000) = (REG32(0x04001000) & ~7) | bg; }

void GXx_SetMasterBrightness_(vu16 *reg, s32 v) {
    *reg = v == 0 ? 0 : v > 0 ? v | 0x4000 : -v | 0x8000;
}

/* Affine background registers: PA PB PC PD (8.8) and the source position of the upper left
 * corner (20.8) so that (cx, cy) is the fixed point of the matrix, seen from (x, y). */
void G2x_SetBGyAffine_(u32 addr, const fx32 *m, s32 cx, s32 cy, s32 x, s32 y) {
    s16 *p = (s16 *)addr;
    s32 *origin = (s32 *)(addr + 8);
    s32 dx = x - cx, dy = y - cy;
    for (int i = 0; i < 4; i++) p[i] = m[i] >> 4;
    origin[0] = ((cx << 12) + m[0] * dx + m[1] * dy) >> 4;
    origin[1] = ((cy << 12) + m[2] * dx + m[3] * dy) >> 4;
}

void G2x_SetBlendAlpha_(u32 *cnt, u32 plane1, u32 plane2, u32 ev1, u32 ev2) {
    *cnt = 0x40 | plane1 | plane2 << 8 | (ev1 | ev2 << 8) << 16;
}

/* cnt[0] BLDCNT, cnt[1] BLDALPHA, cnt[2] BLDY */
void G2x_SetBlendBrightness_(u16 *cnt, u32 plane, s32 v) {
    cnt[0] = plane | (v < 0 ? 0xc0 : 0x80);
    cnt[2] = v < 0 ? -v : v;
}

void G2x_SetBlendBrightnessExt_(u16 *cnt, u32 plane1, u32 plane2, u32 ev1, u32 ev2, s32 v) {
    cnt[1] = ev1 | ev2 << 8;
    G2x_SetBlendBrightness_(cnt, plane1 | plane2 << 8, v);
}

void G2x_ChangeBlendBrightness_(u16 *cnt, s32 v) {
    if ((cnt[0] & 0xc0) == (v < 0 ? 0x80 : 0xc0)) cnt[0] ^= 0x40;
    cnt[2] = v < 0 ? -v : v;
}
