/* Texture memory and the cache of native textures.
 *
 * The game writes DS format images and palettes to dc_vram_tex / dc_vram_texpltt. A texture is
 * decoded to a twiddled 16-bit PVR texture when a polygon first uses it, and dropped when its
 * source memory changes. Dropped textures stay in video memory for two more frames, because the
 * PVR may still be drawing a frame that uses them. */
#include "gfx3d.h"
#include "hires.h"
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

/* Four rows of 4x4 compressed blocks. Returns false when a texel is transparent. */
static bool rows_4x4(const Source *s, u32 y, u16 *d) {
    u32 w = s->w, blocks = w >> 2, first = (y >> 2) * blocks;
    const u8 *texel = &dc_vram_tex[(s->addr + first * 4) & 0x7ffff];
    const u16 *info = (const u16 *)&dc_vram_tex[(block_info(s->addr) + first * 2) & 0x7fffe];
    bool opaque = true;
    for (u32 b = 0; b < blocks; b++, d += 4) {
        u32 k = *info++, p = s->pltt + (k & 0x3fff) * 4;
        u32 c0 = pal16(p), c1 = pal16(p + 2);
        u16 c[4] = { to1555(c0), to1555(c1), 0, 0 };
        switch (k >> 14) {
        case 0: c[2] = to1555(pal16(p + 4)); break;
        case 1: c[2] = to1555(blend5(c0, c1, 1, 1, 1)); break;
        case 2: c[2] = to1555(pal16(p + 4)); c[3] = to1555(pal16(p + 6)); break;
        case 3: c[2] = to1555(blend5(c0, c1, 5, 3, 3)); c[3] = to1555(blend5(c0, c1, 3, 5, 3)); break;
        }
        u16 *o = d;
        for (u32 i = 0; i < 4; i++, o += w) {
            u32 bits = *texel++;
            o[0] = c[bits & 3]; o[1] = c[bits >> 2 & 3]; o[2] = c[bits >> 4 & 3]; o[3] = c[bits >> 6];
            if (!(k >> 15) && (bits & bits >> 1 & 0x55)) opaque = false;    /* colour 3 of these kinds */
        }
    }
    return opaque;
}

/* Decodes the rows y to y + 3 one behind the other. Returns true when all texels are certainly opaque. */
static bool decode_rows(const Source *s, u32 y, u16 *d) {
    static const u8 kShift[8] = { 0, 0, 2, 1, 0, 0, 0, 0 };
    u32 w = s->w, n = w * 4;
    if (s->fmt == 5) return rows_4x4(s, y, d);
    if (s->fmt == 7) {
        const u16 *p = (const u16 *)&dc_vram_tex[(s->addr + y * w * 2) & 0x7fffe];
        u32 all = 0x8000;
        for (; n; n--) {
            u32 c = *p++;
            all &= c;
            *d++ = c & 0x8000 ? to1555(c) : 0;
        }
        return all != 0;
    }
    const u8 *p = &dc_vram_tex[(s->addr + (y * w >> kShift[s->fmt])) & 0x7ffff];
    const u16 *pal = s->pal;
    u16 all = OPAQUE;
    switch (s->fmt) {
    case 1:
        for (; n; n--) {
            u32 v = *p++, al = v >> 5;
            *d++ = to4444(pal16(s->pltt + (v & 31) * 2), al << 2 | al >> 1);
        }
        break;
    case 2:
        for (; n; n -= 4, d += 4) {
            u32 v = *p++;
            u16 a = pal[v & 3], b = pal[v >> 2 & 3], c = pal[v >> 4 & 3], e = pal[v >> 6];
            d[0] = a; d[1] = b; d[2] = c; d[3] = e;
            all &= a & b & c & e;
        }
        break;
    case 3:
        for (; n; n -= 2, d += 2) {
            u32 v = *p++;
            u16 a = pal[v & 15], b = pal[v >> 4];
            d[0] = a; d[1] = b;
            all &= a & b;
        }
        break;
    case 4:
        for (; n; n--) { u16 a = pal[*p++]; *d++ = a; all &= a; }
        break;
    case 6:
        for (; n; n--) {
            u32 v = *p++;
            *d++ = to4444(pal16(s->pltt + (v & 7) * 2), v >> 3);
        }
        break;
    }
    return all != 0;
}

/* Position of the 4x4 block at texel (x, y) in a twiddled image: Morton order with y in the low bits, in
 * squares along the longer side. */
static inline u32 twiddle(u32 x, u32 y, u32 mask, u32 shift) {
    u32 t = sSpread[x & mask] << 1 | sSpread[y & mask];
    return t + ((x & ~mask) + (y & ~mask)) * (1u << shift);
}

/* Four rows to the twiddled image. A block of 4x4 texels is one cache line there. */
static void put_blocks(const Source *s, u32 y, const u16 *const row[4], u16 *out) {
    u32 side = s->w < s->h ? s->w : s->h, shift = __builtin_ctz(side);
    const u32 *a = (const u32 *)row[0], *b = (const u32 *)row[1], *c = (const u32 *)row[2], *e = (const u32 *)row[3];
    for (u32 x = 0; x < s->w; x += 4) {
        u32 *d = (u32 *)(out + twiddle(x, y, side - 1, shift));
        u32 p = *a++, q = *b++;
        arch_dcache_alloc_line_with_value(d, (p & 0xffff) | q << 16);
        d[1] = p >> 16 | (q & 0xffff0000);
        p = *c++; q = *e++;
        d[2] = (p & 0xffff) | q << 16; d[3] = p >> 16 | (q & 0xffff0000);
        p = *a++; q = *b++;
        d[4] = (p & 0xffff) | q << 16; d[5] = p >> 16 | (q & 0xffff0000);
        p = *c++; q = *e++;
        d[6] = (p & 0xffff) | q << 16; d[7] = p >> 16 | (q & 0xffff0000);
    }
}

/* A row with the transparent texels coloured like the opaque one to the left, to the right or below, or else
 * like the texel above, whose colour may come from its own neighbours. */
static void fill_row(u16 *f, const u16 *cur, const u16 *next, const u16 *prev, u32 w) {
    for (u32 x = 0; x < w; x += 2) {
        u32 v = *(const u32 *)&cur[x], bits = v & 0x80008000;
        if (bits == 0x80008000) {                                   /* both are opaque */
            *(u32 *)&f[x] = v;
            continue;
        }
        u32 left = x ? cur[x - 1] : 0, right = x + 2 < w ? cur[x + 2] : 0;
        if (!(bits | (*(const u32 *)&next[x] & 0x80008000) | ((left | right) & OPAQUE))) {
            *(u32 *)&f[x] = *(const u32 *)&prev[x] & 0x7fff7fff;    /* nothing opaque around them */
            continue;
        }
        u32 a = v & 0xffff, b = v >> 16;
        if (a & OPAQUE) f[x] = a;
        else f[x] = (left & OPAQUE ? left : b & OPAQUE ? b : next[x] & OPAQUE ? next[x] : prev[x]) & ~OPAQUE;
        if (b & OPAQUE) f[x + 1] = b;
        else f[x + 1] = (a & OPAQUE ? a : right & OPAQUE ? right : next[x + 1] & OPAQUE ? next[x + 1] : prev[x + 1]) & ~OPAQUE;
    }
}

/* Decodes to a twiddled image and returns the kind. Transparent texels take the colour of an opaque
 * neighbour, so that filtering does not bring in the unused palette colour. */
static u8 __attribute__((noinline)) decode(const Source *s, u16 *out) {
    static u16 raw[2][4 * 1024] __attribute__((aligned(32))), filled[4][1024] __attribute__((aligned(32)));
    static const u16 kNone[1024] __attribute__((aligned(4)));
    const u16 *prev = kNone, *row[4];
    bool soft = s->fmt == 1 || s->fmt == 6, clear = false, partial = false;
    u32 w = s->w, now = 0;

    bool opaque = decode_rows(s, 0, raw[0]);
    for (u32 y = 0; y < s->h; y += 4) {
        bool last = y + 4 == s->h, next_opaque = true, ahead = false;
        for (u32 i = 0; i < 4; i++) row[i] = raw[now] + i * w;
        if (soft) {
            for (const u16 *p = row[0], *end = p + 4 * w; p < end && !partial; p++) {
                u32 a = *p & 0xf000;
                if (a == 0) clear = true;
                else if (a != 0xf000) partial = true;
            }
        } else if (!opaque) {
            clear = true;
            for (u32 i = 0; i < 4; i++) {
                const u16 *cur = row[i], *next = i < 3 ? row[i + 1] : raw[now ^ 1];
                u16 *f = filled[i];
                if (i == 3 && !last) { next_opaque = decode_rows(s, y + 4, raw[now ^ 1]); ahead = true; }
                bool below = !(last && i == 3);
                fill_row(f, cur, below ? next : kNone, prev, w);
                prev = row[i] = f;
            }
        }
        if (opaque || soft) prev = row[3];
        put_blocks(s, y, row, out);
        if (!last && !ahead) next_opaque = decode_rows(s, y + 4, raw[now ^ 1]);
        now ^= 1;
        opaque = next_opaque;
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

void gfx3d_tex_forget(void) {
    invalidate(0, 0, sizeof dc_vram_tex);
    invalidate(1, 0, sizeof dc_vram_texpltt);
}

/* Only while the PVR draws nothing and no picture is open. */
void gfx3d_tex_free_retired(void) {
    free_retired(0);
}

void gfx3d_tex_check(void) {
    if (sGeneration != dc_tex_generation) {     /* written without the GX_Load* functions */
        sGeneration = dc_tex_generation;
        gfx3d_tex_forget();
    }
}

void gfx3d_tex_frame_begin(void) {
    free_retired(3);
    hires_frame();
    gfx3d_tex_check();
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

/* The enlarged picture of a texture, or NULL. */
static const HiresTex *__attribute__((noinline)) enlarged(const Source *s, const GfxTex *ranges) {
    HiresKey k;
    u32 size = ranges->hi[0] - ranges->lo[0], colors = 0;
    hires_begin(&k, 0, s->fmt, s->w, s->h, s->clear0 && s->fmt >= 2 && s->fmt <= 4);
    if (s->addr + size > sizeof dc_vram_tex) return NULL;
    const u8 *p = &dc_vram_tex[s->addr], *end = p + size;
    hires_add(&k, p, size);
    if (s->fmt == 5) {
        static const u8 used[4] = { 3, 2, 4, 2 };
        const u16 *info = (const u16 *)&dc_vram_tex[block_info(s->addr)];
        for (u32 i = 0; i < size / 4; i++) {
            u32 n = (info[i] & 0x3fff) * 2 + used[info[i] >> 14];
            if (n > colors) colors = n;
        }
        hires_add(&k, info, size / 2);
    } else if (s->fmt != 7) {
        for (; p < end; p++) {
            u32 v = *p, n;
            if (s->fmt == 2) {
                n = v & 3;
                for (u32 i = 2; i < 8; i += 2) if ((v >> i & 3) > n) n = v >> i & 3;
            } else if (s->fmt == 3) n = (v & 15) > v >> 4 ? v & 15 : v >> 4;
            else n = s->fmt == 1 ? v & 31 : s->fmt == 6 ? v & 7 : v;
            if (n > colors) colors = n;
        }
        colors++;
    }
    if (s->pltt + colors * 2 > sizeof dc_vram_texpltt) return NULL;
    hires_add(&k, &dc_vram_texpltt[s->pltt], colors * 2);
    return hires_find(&k);
}

/* The pages of the menus are not shown at whole multiples of a DS pixel. At twice its size, each pixel
 * repeated, a small picture keeps strokes of the same width when it is filtered. */
#define DOUBLED_MAX 0x8000              /* texels */
#define DOUBLED_ROOM 0x180000           /* bytes that stay free */

static bool doubled(const Source *s) {
    return gfx3d_menu && s->fmt >= 2 && s->fmt <= 4 && s->w * s->h <= DOUBLED_MAX && s->w <= 512 && s->h <= 512
        && pvr_mem_available() > DOUBLED_ROOM;
}

/* The texels are twiddled: the four of a pixel follow each other. */
static void double_texels(u16 *t, u32 count) {
    u32 *out = (u32 *)t + count * 2;
    while (count--) {
        u32 v = t[count];
        *--out = v |= v << 16;
        *--out = v;
    }
}

static GfxTex *__attribute__((noinline)) new_texture(GfxTex **head, u32 key, u32 pltt) {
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

    GfxTex *e = calloc(1, sizeof *e);
    if (!e) return NULL;
    e->key = key;
    e->pltt = pltt;
    set_ranges(e, &s);
    if (hires_on) {
        const HiresTex *t = enlarged(&s, e);
        if (t) {
            if (t->copy) {
                while (!(e->vram = pvr_mem_malloc(t->bytes)))
                    if (!evict_one()) { free(e); return NULL; }
                hires_upload(t, e->vram);
            }
            e->mode3 = hires_mode3(t, e->vram);
            e->kind = gfx3d_menu && t->kind == TK_CUTOUT ? TK_ALPHA : t->kind;     /* as below */
            e->grow = t->grow;
            e->mipmaps = (t->mode & HM_MIPMAP) != 0;
            e->next = *head;
            *head = e;
            return e;
        }
    }

    u32 bytes = s.w * s.h * 2;
    if (doubled(&s)) {
        e->grow = 1;
        bytes *= 4;
    }
    if (bytes > sStageSize) {
        free(sStage);
        sStage = memalign(32, bytes);
        sStageSize = sStage ? bytes : 0;
        if (!sStage) { free(e); return NULL; }
    }
    while (!(e->vram = pvr_mem_malloc(bytes)))
        if (!evict_one()) { free(e); return NULL; }
    e->kind = decode(&s, (u16 *)sStage);
    if (e->grow) double_texels((u16 *)sStage, bytes / 8);
    /* Pages of the menus: cut-outs are blended, so that filtering gives them smooth edges. */
    if (gfx3d_menu && e->kind == TK_CUTOUT) e->kind = TK_ALPHA;
    pvr_txr_load(sStage, e->vram, bytes);

    pvr_poly_hdr_mode3_t m = {
        .txr_base = to_pvr_txr_ptr(e->vram),
        .pixel_mode = s.fmt == 1 || s.fmt == 6 ? PVR_PIXEL_MODE_ARGB4444 : PVR_PIXEL_MODE_ARGB1555,
    };
    memcpy(&e->mode3, &m, 4);
    e->next = *head;
    *head = e;
    return e;
}

GfxTex *gfx3d_tex_get(u32 teximage, u32 pltt) {
    u32 key = teximage & KEY_BITS;
    if ((key >> 26 & 7) == 7) pltt = 0;     /* direct colour */
    GfxTex **head = &sTable[bucket(key, pltt)], *e;
    for (e = *head; e; e = e->next)
        if (e->key == key && e->pltt == pltt) goto found;

    e = new_texture(head, key, pltt);
    if (!e) return NULL;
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
