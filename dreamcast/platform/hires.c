/* The enlarged textures of the optional second disc.
 *
 * data/hires/<place>.hrp holds the pictures of one track, one character or of everything that all races share
 * ("race"), as tools/pack_textures.py wrote them. The files of a race are read while it loads and stay until it
 * is over: those of the track and the characters in texture memory, because nearly all of them are used. "race"
 * has the effects, items and displays of all races, of which one race needs a part: it stays in main memory and
 * the texture caches copy what they use. The caches look up each picture that they make by a hash of its texels
 * and palette and take the enlarged one when there is one, so nothing in the game knows about them. Without the
 * files hires_on stays false and nothing else changes.
 *
 * The menus have more pictures than fit, but may read from the disc as the game does there: only the table of
 * "menu" is loaded, and a picture is read when it is first shown. What one menu shows lies together in the file. */
#include "hires.h"
#include "gfx3d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 12
#define KEEP_VIDEO (640u * 1024)        /* stays free for the textures that have no enlarged one, and for copies */
#define KEEP_MAIN (3584u * 1024)        /* for the voices of the racers (voices.c) and the race itself */
#define PIECE (64u * 1024)

typedef struct {
    HiresTex *table;
    u32 count;
    pvr_ptr_t vram;             /* one of the two */
    u8 *data;
} File;

bool hires_on;
static File sFiles[MAX_FILES];
static u32 sFileCount;
static pvr_ptr_t sOld[MAX_FILES];       /* the last pictures may still use them */
static u32 sOldCount, sOldFrame;

/* --- keys ------------------------------------------------------------------------------------------------ */

/* k = (k ^ byte) * 0x100000001b3 */
void hires_add(HiresKey *k, const void *p, u32 bytes) {
    const u8 *b = p, *end = b + bytes;
    u32 lo = k->lo, hi = k->hi;
    while (b < end) {
        lo ^= *b++;
        u64 m = (u64)lo * 0x1b3;
        hi = hi * 0x1b3 + (u32)(m >> 32) + (lo << 8);
        lo = (u32)m;
    }
    k->lo = lo;
    k->hi = hi;
}

void hires_begin(HiresKey *k, u32 kind, u32 format, u32 w, u32 h, u32 clear0) {
    u8 head[8] = { (u8)kind, (u8)format, (u8)w, (u8)(w >> 8), (u8)h, (u8)(h >> 8), (u8)clear0, 0 };
    k->lo = 0x84222325;
    k->hi = 0xcbf29ce4;
    hires_add(k, head, sizeof head);
}

const HiresTex *hires_find(const HiresKey *k) {
    for (u32 i = 0; i < sFileCount; i++) {
        const File *f = &sFiles[i];
        u32 a = 0, b = f->count;
        while (a < b) {
            u32 m = (a + b) / 2;
            const HiresTex *t = &f->table[m];
            if (t->key[1] == k->hi && t->key[0] == k->lo) return t->bytes ? t : NULL;
            if (t->key[1] < k->hi || (t->key[1] == k->hi && t->key[0] < k->lo)) a = m + 1;
            else b = m;
        }
    }
    return NULL;
}

u32 hires_mode3(const HiresTex *t, pvr_ptr_t copy) {
    static const u8 format[3] = { PVR_PIXEL_MODE_ARGB1555, PVR_PIXEL_MODE_RGB565, PVR_PIXEL_MODE_ARGB4444 };
    pvr_poly_hdr_mode3_t m = {
        .txr_base = to_pvr_txr_ptr((pvr_ptr_t)((copy ? (u32)(uintptr_t)copy : t->at) - t->skip * 8u)),
        .pixel_mode = format[t->mode & 7],
        .vq_en = (t->mode & HM_VQ) != 0,
        .mipmap_en = (t->mode & HM_MIPMAP) != 0,
    };
    u32 r;
    memcpy(&r, &m, 4);
    return r;
}

/* --- loading ------------------------------------------------------------------------------------------------ */

static void free_old(void) {
    while (sOldCount) pvr_mem_free(sOld[--sOldCount]);
}

/* Reads one file. When texture memory runs short, its last pictures stay as they are on the game's own disc. */
static void load_file(const char *place, u8 *piece, bool in_main) {
    char path[0x40];
    DcFile in;
    u32 head[4];
    snprintf(path, sizeof path, "hires/%s.hrp", place);
    if (sFileCount == MAX_FILES || !dc_file_open(&in, path)) return;
    File *f = &sFiles[sFileCount];
    if (dc_file_read(&in, piece, PIECE) < sizeof head) return;
    memcpy(head, piece, sizeof head);
    u32 start = (sizeof head + head[1] * sizeof(HiresTex) + 31) & ~31u, size = head[2], room = pvr_mem_available();
    if (memcmp(head, "HRP1", 4) || !head[1] || start > PIECE || start + size > in.size) {
        dbglog(DBG_WARNING, "hires: %s is damaged\n", path);
        return;
    }
    if (in_main) {
        if (dc_memory_free() < size + KEEP_MAIN || !(f->data = memalign(32, size))) in_main = false;
        else room = size + KEEP_VIDEO;
    }
    room = room > KEEP_VIDEO ? (room - KEEP_VIDEO) & ~31u : 0;
    if (size > room) size = room;
    f->table = malloc(head[1] * sizeof(HiresTex));
    while (!in_main && size >= 32 && !(f->vram = pvr_mem_malloc(size))) size = size * 3 / 4 & ~31u;     /* in pieces */
    if (!f->table || size < 32) {
        if (f->vram) pvr_mem_free(f->vram);
        free(f->data);
        free(f->table);
        *f = (File){ 0 };
        return;
    }
    f->count = head[1];
    memcpy(f->table, piece + sizeof head, f->count * sizeof(HiresTex));

    u32 done = PIECE - start < size ? PIECE - start : size;
    if (in_main) {
        memcpy(f->data, piece + start, done);
        if (done < size) done += dc_file_read(&in, f->data + done, size - done);
    } else pvr_txr_load(piece + start, f->vram, done);
    while (done < size && !in_main) {
        u32 n = size - done < PIECE ? size - done : PIECE;
        if (dc_file_read(&in, piece, n) != n) break;
        pvr_txr_load(piece, (u8 *)f->vram + done, n);
        done += n;
    }
    u32 lost = 0;
    for (u32 i = 0; i < f->count; i++) {
        HiresTex *t = &f->table[i];
        t->copy = in_main ? HIRES_MAIN : HIRES_THERE;
        if (t->at + t->bytes <= done) t->at += (u32)(uintptr_t)(in_main ? (void *)f->data : f->vram);
        else { t->bytes = 0; lost++; }
    }
    sFileCount++;
    hires_on = true;
    if (lost) dbglog(DBG_INFO, "hires: no texture memory for %lu of %lu in %s\n", lost, f->count, path);
}

/* --- menus --------------------------------------------------------------------------------------------------- */

static DcFile sMenu;
static u32 sMenuData;                   /* where the pictures begin in the file */
static u8 *sWindow;                     /* a part of the file */
static u32 sWindowAt, sWindowSize;

static void open_menu(void) {
    u32 head[4];
    if (!dc_file_open(&sMenu, "hires/menu.hrp") || dc_file_read(&sMenu, head, sizeof head) != sizeof head
        || memcmp(head, "HRP1", 4)) return;
    File *f = &sFiles[0];
    u32 bytes = head[1] * sizeof(HiresTex);
    f->table = malloc(bytes);
    sWindow = memalign(32, PIECE);
    sWindowSize = 0;
    if (!f->table || !sWindow || dc_file_read(&sMenu, f->table, bytes) != bytes) {
        free(f->table);
        free(sWindow);
        f->table = NULL;
        sWindow = NULL;
        return;
    }
    f->count = head[1];
    sMenuData = (sizeof head + bytes + 31) & ~31u;
    for (u32 i = 0; i < f->count; i++) f->table[i].copy = HIRES_DISC;
    sFileCount = 1;
    hires_on = true;
}

void hires_upload(const HiresTex *t, pvr_ptr_t vram) {
    if (t->copy == HIRES_MAIN) {
        pvr_txr_load((const void *)(uintptr_t)t->at, vram, t->bytes);
        return;
    }
    for (u32 done = 0; done < t->bytes;) {
        u32 at = sMenuData + t->at + done, n;
        if (at < sWindowAt || at >= sWindowAt + sWindowSize) {
            sWindowAt = at & ~2047u;
            sMenu.pos = sWindowAt;
            sWindowSize = dc_file_read(&sMenu, sWindow, PIECE);
            if (at >= sWindowAt + sWindowSize) { sWindowSize = 0; return; }
        }
        n = sWindowAt + sWindowSize - at;
        if (n > t->bytes - done) n = t->bytes - done;
        pvr_txr_load(sWindow + (at - sWindowAt), (u8 *)vram + done, n);
        done += n;
    }
}

/* --- races ---------------------------------------------------------------------------------------------------- */

extern u8 *gRace, *gRacers[];
/* TrackTable, and the entries that it points to: u32 key, then a TrackInfo, which begins with the folder name. */
typedef struct { s32 current, count, capacity; const struct { u32 key; char name[0x14]; u8 rest[0x10]; } *entries; } TrackTable;
extern const TrackTable *gTrackTable;
typedef struct { const char *folder; u8 rest[0x14]; } CharacterInfo;
extern CharacterInfo kCharacters[];
#define S32(p, o) (*(const s32 *)((p) + (o)))
#define NUM_CHARACTERS 20

/* "race" in main memory is the same for all races and stays for good: 1.8 MB that come and go would break up the heap. */
static File sShared;

void hires_load_race(void) {
    DcFile any;                                 /* the usual disc has none */
    if (!dc_file_open(&any, "hires/race.hrp")) return;
    u32 start = (u32)timer_ms_gettime64(), before = pvr_mem_available(), used = 0;
    hires_drop();
    u8 *piece = memalign(32, PIECE);
    if (!piece) return;
    if (!dc_frame_open) {                       /* the race before this one: no picture came since then */
        pvr_wait_ready();
        pvr_wait_render_done();
        free_old();
        gfx3d_tex_free_retired();
    } else dbglog(DBG_INFO, "hires: a picture is open, old textures stay\n");
    if (sShared.data) sFiles[sFileCount++] = sShared;
    else {
        load_file("race", piece, true);
        if (sFileCount && sFiles[0].data) sShared = sFiles[0];
    }
    load_file(gTrackTable->entries[gTrackTable->current].name, piece, false);
    s32 count = S32(gRace, 0x774);
    for (s32 i = 0; i < count && i < 8; i++) {
        u32 c = gRacers[i] != NULL ? (u32)S32(gRacers[i], 0x83c) : NUM_CHARACTERS;
        if (c >= NUM_CHARACTERS || used >> c & 1) continue;
        used |= 1u << c;
        load_file(kCharacters[c].folder, piece, false);
    }
    free(piece);
    gfx3d_tex_forget();                         /* what was made before gets its enlarged picture too */
    gfx2d_forget();
    dbglog(DBG_INFO, "hires: %lu files, %lu KB of texture memory in %lu ms\n", sFileCount, (before - (u32)pvr_mem_available()) / 1024,
           (u32)timer_ms_gettime64() - start);
}

void hires_drop(void) {
    if (!hires_on) return;
    hires_on = false;
    gfx3d_tex_forget();
    gfx2d_forget();
    if (sOldCount) { pvr_wait_ready(); pvr_wait_render_done(); free_old(); }
    for (u32 i = 0; i < sFileCount; i++) {
        if (sFiles[i].data) continue;           /* sShared */
        free(sFiles[i].table);
        if (sFiles[i].vram) sOld[sOldCount++] = sFiles[i].vram;
        sFiles[i] = (File){ 0 };
    }
    free(sWindow);
    sWindow = NULL;
    sFileCount = 0;
    sOldFrame = dc_frame_number;
}

void hires_frame(void) {
    static bool absent;
    if (sOldCount && dc_frame_number - sOldFrame >= 3) free_old();
    if (hires_on || absent || gRace != NULL) return;
    open_menu();
    absent = !hires_on;
}
