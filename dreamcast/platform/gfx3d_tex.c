/* Texture memory and the cache of native textures.
 *
 * The game writes DS format images and palettes to dc_vram_tex / dc_vram_texpltt. A texture is
 * decoded to a twiddled 16-bit PVR texture when a polygon first uses it, and dropped when its
 * source memory changes. Dropped textures stay in video memory for two more frames, because the
 * PVR may still be drawing a frame that uses them. */
#include "gfx3d.h"
#include <malloc.h>
#include <stdlib.h>
#include <string.h>

#define BUCKETS 256
#define KEY_BITS 0x3ff0ffffu        /* TEXIMAGE_PARAM without repeat, flip and generation mode */

static GfxTex *sTable[BUCKETS];
static GfxTex *sRetired;            /* no longer valid, video memory not free yet */
static u32 sGeneration;
static u32 sSpread[1024];           /* bits of 0..1023 spread to even positions */
static u8 *sStage;                  /* decoded image before the upload */
static u32 sStageSize;

void gfx3d_tex_init(void) {
    for (u32 i = 0; i < 1024; i++) {
        u32 r = 0;
        for (u32 b = 0; b < 10; b++) r |= (i >> b & 1) << (b * 2);
        sSpread[i] = r;
    }
}

/* --- decoder ------------------------------------------------------------------------------------ */

#define OPAQUE 0x8000u

static inline u16 to1555(u32 c) {
    return OPAQUE | (c & 31) << 10 | (c & 0x3e0) | (c >> 10 & 31);
}
static inline u16 to4444(u32 c, u32 alpha5) {
    return (alpha5 >> 1) << 12 | (c >> 1 & 15) << 8 | (c >> 6 & 15) << 4 | (c >> 11 & 15);
}
static inline u32 pal16(u32 byte_offset) {
    return *(const u16 *)&dc_vram_texpltt[byte_offset & 0x1fffe];
}
static inline u8 tex8(u32 a) { return dc_vram_tex[a & 0x7ffff]; }

typedef struct {
    u32 fmt, addr, pltt, w, h;
    bool clear0;            /* palette colour 0 is transparent */
    u16 pal[256];           /* converted palette */
} Source;

/* Address of the 4x4 block information that belongs to texel data at addr. */
static u32 block_info(u32 addr) {
    return 0x20000 + ((addr & 0x1ffff) >> 1) + ((addr & 0x40000) >> 2);
}

static inline u32 blend5(u32 a, u32 b, u32 ka, u32 kb, u32 shift) {
    u32 r = 0;
    for (u32 s = 0; s < 15; s += 5) r |= (((a >> s & 31) * ka + (b >> s & 31) * kb) >> shift) << s;
    return r;
}

static void row_4x4(const Source *s, u32 y, u16 *d) {
    u32 blocks = s->w >> 2, first = (y >> 2) * blocks, info = block_info(s->addr);
    for (u32 b = 0; b < blocks; b++) {
        u32 bits = tex8(s->addr + (first + b) * 4 + (y & 3));
        u32 k = *(const u16 *)&dc_vram_tex[(info + (first + b) * 2) & 0x7fffe];
        u32 p = s->pltt + (k & 0x3fff) * 4;
        u32 c0 = pal16(p), c1 = pal16(p + 2);
        u16 c[4] = { to1555(c0), to1555(c1), 0, 0 };
        switch (k >> 14) {
        case 0: c[2] = to1555(pal16(p + 4)); break;
        case 1: c[2] = to1555(blend5(c0, c1, 1, 1, 1)); break;
        case 2: c[2] = to1555(pal16(p + 4)); c[3] = to1555(pal16(p + 6)); break;
        case 3: c[2] = to1555(blend5(c0, c1, 5, 3, 3)); c[3] = to1555(blend5(c0, c1, 3, 5, 3)); break;
        }
        for (u32 i = 0; i < 4; i++, bits >>= 2) *d++ = c[bits & 3];
    }
}

static void decode_row(const Source *s, u32 y, u16 *d) {
    u32 w = s->w, a = s->addr;
    switch (s->fmt) {
    case 1:
        for (u32 x = 0; x < w; x++) {
            u32 v = tex8(a + y * w + x), al = v >> 5;
            d[x] = to4444(pal16(s->pltt + (v & 31) * 2), al << 2 | al >> 1);
        }
        break;
    case 2:
        for (u32 x = 0; x < w; x++) d[x] = s->pal[tex8(a + (y * w + x) / 4) >> (x & 3) * 2 & 3];
        break;
    case 3:
        for (u32 x = 0; x < w; x++) d[x] = s->pal[tex8(a + (y * w + x) / 2) >> (x & 1) * 4 & 15];
        break;
    case 4:
        for (u32 x = 0; x < w; x++) d[x] = s->pal[tex8(a + y * w + x)];
        break;
    case 5:
        row_4x4(s, y, d);
        break;
    case 6:
        for (u32 x = 0; x < w; x++) {
            u32 v = tex8(a + y * w + x);
            d[x] = to4444(pal16(s->pltt + (v & 7) * 2), v >> 3);
        }
        break;
    case 7:
        for (u32 x = 0; x < w; x++) {
            u32 c = *(const u16 *)&dc_vram_tex[(a + (y * w + x) * 2) & 0x7fffe];
            d[x] = c & 0x8000 ? to1555(c) : 0;
        }
        break;
    }
}

/* Position of texel (x, y) in a twiddled image: Morton order with y in the low bits, in squares
 * along the longer side. */
static inline u32 twiddle(u32 x, u32 y, u32 mask, u32 shift) {
    u32 t = sSpread[x & mask] << 1 | sSpread[y & mask];
    return t + ((x & ~mask) + (y & ~mask)) * (1u << shift);
}

/* Decodes to a twiddled image and returns the kind. Transparent texels take the colour of an opaque
 * neighbour, so that filtering does not bring in the unused palette colour. */
static u8 decode(const Source *s, u16 *out) {
    static u16 rows[3][1024];
    u16 *prev = rows[0], *cur = rows[1], *next = rows[2];
    bool soft = s->fmt == 1 || s->fmt == 6, clear = false, partial = false;
    u16 amask = soft ? 0xf000 : 0x8000;
    u32 side = s->w < s->h ? s->w : s->h, shift = __builtin_ctz(side);

    decode_row(s, 0, cur);
    memset(prev, 0, s->w * 2);
    for (u32 y = 0; y < s->h; y++) {
        bool last = y + 1 == s->h;
        if (!last) decode_row(s, y + 1, next);
        for (u32 x = 0; x < s->w; x++) {
            u16 c = cur[x], a = c & amask;
            if (a == 0 && !soft) {
                u16 n = 0;
                clear = true;
                if (x && (cur[x - 1] & amask)) n = cur[x - 1];
                else if (x + 1 < s->w && (cur[x + 1] & amask)) n = cur[x + 1];
                else if (!last && (next[x] & amask)) n = next[x];
                else n = prev[x];
                prev[x] = c = n & ~amask;
            } else {
                if (a == 0) clear = true;
                else if (a != amask) partial = true;
                prev[x] = c;
            }
            out[twiddle(x, y, side - 1, shift)] = c;
        }
        u16 *t = cur; cur = next; next = t;
    }
    return partial ? TK_ALPHA : clear ? TK_CUTOUT : TK_OPAQUE;
}

/* --- cache ------------------------------------------------------------------------------------------- */

static inline u32 bucket(u32 key, u32 pltt) {
    u32 h = key ^ pltt << 9;
    return (h ^ h >> 8 ^ h >> 20) & (BUCKETS - 1);
}

static void free_entry(GfxTex *e) {
    if (e->vram) pvr_mem_free(e->vram);
    free(e);
}

static inline bool idle(const GfxTex *e) { return dc_frame_number - e->last_used >= 2; }

static void retire(GfxTex **link) {
    GfxTex *e = *link;
    *link = e->next;
    e->next = sRetired;
    sRetired = e;
    gfx3d_hdr_serial++;
}

/* The PVR has certainly finished after three frames, after two only with dc_wait_render. */
static bool free_retired(u32 age) {
    bool any = false;
    for (GfxTex **p = &sRetired; *p;) {
        GfxTex *e = *p;
        if (dc_frame_number - e->last_used >= age) { *p = e->next; free_entry(e); any = true; }
        else p = &e->next;
    }
    return any;
}

/* Frees memory: retired textures, or the one that was not used for the longest time. */
static bool evict_one(void) {
    dc_wait_render();
    if (free_retired(2)) return true;
    GfxTex **best = NULL;
    for (u32 i = 0; i < BUCKETS; i++)
        for (GfxTex **p = &sTable[i]; *p; p = &(*p)->next)
            if (idle(*p) && (!best || (s32)((*p)->last_used - (*best)->last_used) < 0)) best = p;
    if (!best) return false;
    GfxTex *e = *best;
    *best = e->next;
    free_entry(e);
    gfx3d_hdr_serial++;
    return true;
}

/* A range changed: [lo, hi) in texture memory (space 0) or palette memory (space 1). */
static void invalidate(u32 space, u32 lo, u32 hi) {
    for (u32 i = 0; i < BUCKETS; i++)
        for (GfxTex **p = &sTable[i]; *p;) {
            const GfxTex *e = *p;
            bool hit = space ? lo < e->hi[2] && hi > e->lo[2]
                             : (lo < e->hi[0] && hi > e->lo[0]) || (lo < e->hi[1] && hi > e->lo[1]);
            if (hit) retire(p);
            else p = &(*p)->next;
        }
    ge.hdr_dirty = true;
}

void gfx3d_tex_frame_begin(void) {
    free_retired(3);
    if (sGeneration != dc_tex_generation) {     /* written without the GX_Load* functions */
        sGeneration = dc_tex_generation;
        invalidate(0, 0, sizeof dc_vram_tex);
        invalidate(1, 0, sizeof dc_vram_texpltt);
    }
}

void gfx3d_tex_keep(void) {
    for (u32 i = 0; i < BUCKETS; i++)
        for (GfxTex *e = sTable[i]; e; e = e->next)
            if (!idle(e)) e->last_used = dc_frame_number;
    for (GfxTex *e = sRetired; e; e = e->next) e->last_used = dc_frame_number;
}

static void set_ranges(GfxTex *e, const Source *s) {
    static const u8 bpp[8] = { 0, 8, 2, 4, 8, 2, 8, 16 };
    static const u16 colors[8] = { 0, 32, 4, 16, 256, 0, 8, 0 };
    u32 size = s->w * s->h * bpp[s->fmt] / 8;
    memset(e->lo, 0, sizeof e->lo + sizeof e->hi);
    e->lo[0] = s->addr;
    e->hi[0] = s->addr + size;
    e->lo[2] = s->pltt;
    e->hi[2] = s->pltt + colors[s->fmt] * 2;
    if (s->fmt == 5) {
        u32 info = block_info(s->addr), top = 0;
        for (u32 i = 0; i < size / 4; i++) {
            u32 k = *(const u16 *)&dc_vram_tex[(info + i * 2) & 0x7fffe] & 0x3fff;
            if (k > top) top = k;
        }
        e->lo[1] = info;
        e->hi[1] = info + size / 2;
        e->hi[2] = s->pltt + top * 4 + 8;
    }
}

GfxTex *gfx3d_tex_get(u32 teximage, u32 pltt) {
    u32 key = teximage & KEY_BITS;
    if ((key >> 26 & 7) == 7) pltt = 0;     /* direct colour */
    GfxTex **head = &sTable[bucket(key, pltt)], *e;
    for (e = *head; e; e = e->next)
        if (e->key == key && e->pltt == pltt) goto found;

    static Source s;
    s.fmt = key >> 26 & 7;
    s.addr = (key & 0xffff) << 3;
    s.pltt = pltt;
    s.w = 8u << (key >> 20 & 7);
    s.h = 8u << (key >> 23 & 7);
    s.clear0 = key >> 29 & 1;
    if (s.fmt >= 2 && s.fmt <= 4) {
        u32 n = s.fmt == 2 ? 4 : s.fmt == 3 ? 16 : 256;
        for (u32 i = 0; i < n; i++) s.pal[i] = to1555(pal16(pltt + i * 2));
        if (s.clear0) s.pal[0] = 0;
    }

    u32 bytes = s.w * s.h * 2;
    if (bytes > sStageSize) {
        free(sStage);
        sStage = memalign(32, bytes);
        sStageSize = sStage ? bytes : 0;
        if (!sStage) return NULL;
    }
    e = calloc(1, sizeof *e);
    if (!e) return NULL;
    while (!(e->vram = pvr_mem_malloc(bytes)))
        if (!evict_one()) { free(e); return NULL; }
    e->kind = decode(&s, (u16 *)sStage);
    pvr_txr_load(sStage, e->vram, bytes);

    pvr_poly_hdr_mode3_t m = {
        .txr_base = to_pvr_txr_ptr(e->vram),
        .pixel_mode = s.fmt == 1 || s.fmt == 6 ? PVR_PIXEL_MODE_ARGB4444 : PVR_PIXEL_MODE_ARGB1555,
    };
    memcpy(&e->mode3, &m, 4);
    e->key = key;
    e->pltt = pltt;
    set_ranges(e, &s);
    e->next = *head;
    *head = e;
found:
    e->last_used = dc_frame_number;
    return e;
}

/* --- GX load functions ----------------------------------------------------------------------------------- */

static void load(u32 space, u8 *mem, u32 mem_size, const void *src, u32 ofs, u32 size) {
    if (ofs >= mem_size) return;
    if (size > mem_size - ofs) size = mem_size - ofs;
    if (!size || !memcmp(mem + ofs, src, size)) return;
    memcpy(mem + ofs, src, size);
    if (sGeneration == dc_tex_generation) sGeneration++;
    dc_tex_generation++;
    invalidate(space, ofs, ofs + size);
}

void GX_BeginLoadTex(void) {}
void GX_EndLoadTex(void) {}
void GX_BeginLoadTexPltt(void) {}
void GX_EndLoadTexPltt(void) {}
void GX_LoadTex(const void *src, u32 ofs, u32 size) {
    load(0, dc_vram_tex, sizeof dc_vram_tex, src, ofs, size);
}
void GX_LoadTexPltt(const void *src, u32 ofs, u32 size) {
    load(1, dc_vram_texpltt, sizeof dc_vram_texpltt, src, ofs, size);
}
