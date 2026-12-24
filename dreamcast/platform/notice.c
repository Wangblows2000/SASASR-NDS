/* Messages about the memory card, the controllers and the disc.
 *
 * The box, the letters and the button pictures come from the user's GlobalBG package, the one the
 * game's own message boxes use. A message is drawn once into one texture, which then is a single
 * polygon on top of everything else.
 *
 * Boxes that wait for an answer, for a controller during a race or for the disc hold the game: the
 * main thread stays in notice_frame and repeats the last picture, so no game time passes. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include "dc_notice.h"
#include "dc_vram.h"
#include "gfx3d.h"

#define PACKAGE "Resource/SumoToolResources/Assets/GlobalBG.dat"
#define TEX_W 256
#define TEX_H 128
#define BOX_W 224
#define SCALE 2.0f              /* the game's message boxes have this size on the single picture */
#define STRIP_SCALE 1.25f       /* in the menus: under the list, above the button hints, which are long in some languages */
#define STRIP_RIGHT 616.0f
#define STRIP_BOTTOM 390.0f
#define RACE_STRIP_SCALE 1.25f  /* in a race: at the left, above the times (gfx2d_layout.c), off the map */
#define RACE_STRIP_LEFT 24.0f
#define RACE_STRIP_RIGHT 616.0f /* beside the lap times after the race and the title of the pause menu */
#define RACE_STRIP_TOP 22.0f
#define DEPTH 50000.0f

void MI_UncompressLZ8(const void *src, void *dest);
void OS_GetOwnerInfo(void *info);       /* the language is the first byte */

/* --- pictures and font ---------------------------------------------------------------------------- */

typedef struct {
    u32 texture;
    u16 code, u, v, w, h;
    s16 x, advance, ascent, visible;
    u16 pad;
} Glyph;

typedef struct { u8 w, h; u16 *px; } Picture;   /* ARGB1555, 0 = transparent */

#define FONT_KEY 0xd5ab7d9c
#define FONT_STRIDE 128
enum { P_LEFT, P_MIDDLE, P_RIGHT, P_A, P_B, P_COUNT };
static const u32 kPictureKey[P_COUNT] = { 0xa6b32442, 0x05c7a89f, 0x9f3f11da, 0xca47e007, 0xdc01967f };

static Picture sPicture[P_COUNT];
static Glyph *sGlyph;
static u32 sGlyphCount;
static u8 *sFont;                       /* 5 bits opacity, 3 bits colour */
static u16 sFontColour[8];
static pvr_ptr_t sVram;
static bool sReady;
static u8 sLanguage;                    /* column of kNoticeText */

static u32 word(const u8 *p, u32 o) { u32 v; memcpy(&v, p + o, 4); return v; }
static u16 half(const u8 *p, u32 o) { u16 v; memcpy(&v, p + o, 2); return v; }

static u16 argb(u16 c) { return 0x8000 | (c & 31) << 10 | (c & 0x3e0) | (c >> 10 & 31); }

static const u8 *find_block(const u8 *pkg, u32 size, const char *tag)
{
    for (u32 p = 0; p + 16 <= size && word(pkg, p + 12) == 0x44332211; p += word(pkg, p + 4)) {
        if (memcmp(pkg + p, tag, 4) == 0) return pkg + p + 16;
    }
    return NULL;
}

/* Texture record: 0 key, 4 format, 6 and 7 log2 of the stored size / 8, 8 width, 10 height, 12 palette,
 * 16 its bytes, 28 pixels (offsets in the block). */
static const u8 *find_texture(const u8 *ptex, u32 key)
{
    for (u32 i = 0; i < word(ptex, 8); i++) {
        if (word(ptex, 12 + 48 * i) == key) return ptex + 12 + 48 * i;
    }
    return NULL;
}

/* 256 colours, the format of all pictures used here. */
static bool load_picture(const u8 *ptex, u32 key, Picture *out)
{
    const u8 *t = find_texture(ptex, key);
    if (t == NULL || t[4] != 4) return false;
    u32 stride = 8u << t[6];
    const u8 *px = ptex + word(t, 28), *pal = ptex + word(t, 12);
    out->w = half(t, 8);
    out->h = half(t, 10);
    out->px = malloc(out->w * out->h * 2);
    if (out->px == NULL) return false;
    for (u32 y = 0; y < out->h; y++) {
        for (u32 x = 0; x < out->w; x++) {
            u8 c = px[y * stride + x];
            out->px[y * out->w + x] = c != 0 ? argb(half(pal, c * 2)) : 0;
        }
    }
    return true;
}

static bool load_font(const u8 *ptex, const u8 *font)
{
    for (u32 i = 0; i < word(font, 8); i++) {
        const u8 *f = font + 12 + 32 * i;
        if (word(f, 0) != FONT_KEY) continue;
        sGlyphCount = half(f, 4);
        sGlyph = malloc(sGlyphCount * sizeof *sGlyph);
        if (sGlyph == NULL || sGlyphCount == 0) return false;
        memcpy(sGlyph, font + word(f, 8), sGlyphCount * sizeof *sGlyph);
        const u8 *t = find_texture(ptex, sGlyph[0].texture);
        if (t == NULL || t[4] != 6 || 8u << t[6] != FONT_STRIDE) return false;
        u32 bytes = FONT_STRIDE * half(t, 10), colours = word(t, 16) & 0xffff;
        sFont = malloc(bytes);
        if (sFont == NULL) return false;
        memcpy(sFont, ptex + word(t, 28), bytes);
        for (u32 c = 0; c < 8 && c < colours / 2; c++) sFontColour[c] = argb(half(ptex + word(t, 12), c * 2));
        return true;
    }
    return false;
}

void notice_init(void)
{
    static const u8 kColumn[6] = { 0, 0, 1, 2, 3, 4 };  /* of the language numbers of the game */
    u32 info[24];
    DcFile f;
    memset(info, 0, sizeof info);
    OS_GetOwnerInfo(info);
    sLanguage = *(u8 *)info < 6 ? kColumn[*(u8 *)info] : 0;
    if (!dc_file_open(&f, PACKAGE)) return;
    u8 *packed = memalign(32, (f.size + 31) & ~31u), *pkg = NULL;
    if (packed != NULL && dc_file_read(&f, packed, f.size) == f.size && packed[0] == 0x10) {
        u32 size = word(packed, 0) >> 8;
        pkg = memalign(32, size + 32);
        if (pkg != NULL) {
            MI_UncompressLZ8(packed, pkg);
            const u8 *ptex = find_block(pkg, size, "PTEX"), *font = find_block(pkg, size, "FONT");
            bool ok = ptex != NULL && font != NULL && load_font(ptex, font);
            for (int i = 0; ok && i < P_COUNT; i++) ok = load_picture(ptex, kPictureKey[i], &sPicture[i]);
            if (ok) sVram = pvr_mem_malloc(TEX_W * TEX_H * 2);
            sReady = sVram != NULL;
        }
    }
    free(pkg);
    free(packed);
    if (!sReady) dbglog(DBG_ERROR, "notice: no font or no texture memory\n");
}

/* --- drawing into the texture -------------------------------------------------------------------------- */

static u16 *sPx;                        /* TEX_W x TEX_H while a message is made */

static u32 next_char(const char **s)
{
    const u8 *p = (const u8 *)*s;
    u32 c = *p++;
    if (c >= 0xe0) { c = (c & 15) << 12 | (p[0] & 63) << 6 | (p[1] & 63); p += 2; }
    else if (c >= 0xc0) { c = (c & 31) << 6 | (p[0] & 63); p += 1; }
    *s = (const char *)p;
    return c;
}

static const Glyph *glyph(u32 code)
{
    u32 lo = 0, hi = sGlyphCount;
    while (lo < hi) {
        u32 mid = (lo + hi) / 2;
        if (sGlyph[mid].code < code) lo = mid + 1;
        else hi = mid;
    }
    if (lo < sGlyphCount && sGlyph[lo].code == code) return &sGlyph[lo];
    return code == '*' ? NULL : glyph('*');
}

static int text_width(const char *s, const char *end)
{
    int w = 0;
    while (s < end) {
        const Glyph *g = glyph(next_char(&s));
        if (g != NULL) w += g->advance;
    }
    return w;
}

static u16 mix(u16 under, u16 over, u32 a)      /* a: 0..31 */
{
    u32 r = ((over >> 10 & 31) * a + (under >> 10 & 31) * (31 - a)) / 31;
    u32 g = ((over >> 5 & 31) * a + (under >> 5 & 31) * (31 - a)) / 31;
    u32 b = ((over & 31) * a + (under & 31) * (31 - a)) / 31;
    return 0x8000 | r << 10 | g << 5 | b;
}

static int put_text(int x, int y, const char *s, const char *end)
{
    while (s < end) {
        const Glyph *g = glyph(next_char(&s));
        if (g == NULL) continue;
        for (int j = 0; g->visible && j < g->h; j++) {
            for (int i = 0; i < g->w; i++) {
                int px = x + g->x + i, py = y - g->ascent + j;
                u8 t = sFont[(g->v + j) * FONT_STRIDE + g->u + i];
                if ((t >> 3) == 0 || px < 0 || px >= TEX_W || py < 0 || py >= TEX_H) continue;
                u16 *p = &sPx[py * TEX_W + px];
                *p = mix(*p, sFontColour[t & 7], t >> 3);
            }
        }
        x += g->advance;
    }
    return x;
}

/* The words of one line that fit; *next: start of the following line. */
static const char *line_end(const char *s, int room, const char **next)
{
    const char *fit = NULL;
    for (const char *p = s;; p++) {
        if (*p != ' ' && *p != '\n' && *p != 0) continue;
        if (fit != NULL && text_width(s, p) > room) {
            *next = fit + 1;
            return fit;
        }
        fit = p;
        if (*p != ' ') {
            *next = *p != 0 ? p + 1 : p;
            return p;
        }
    }
}

static void put_picture(int x, int y, const Picture *p)
{
    for (int j = 0; j < p->h; j++) {
        for (int i = 0; i < p->w; i++) {
            u16 c = p->px[j * p->w + i];
            if (c != 0) sPx[(y + j) * TEX_W + x + i] = c;
        }
    }
}

/* Row `from` of the box pictures (0..127) becomes row y of the texture. */
static void box_row(int y, int from, int w)
{
    const Picture *l = &sPicture[P_LEFT], *m = &sPicture[P_MIDDLE], *r = &sPicture[P_RIGHT];
    u16 *d = &sPx[y * TEX_W];
    for (int x = 0; x < l->w; x++) d[x] = l->px[from * l->w + x];
    for (int x = l->w; x < w - r->w; x++) d[x] = m->px[from * m->w + x % m->w];
    for (int x = 0; x < r->w; x++) d[w - r->w + x] = r->px[from * r->w + x];
}

#define LINE 11
#define TOP_ROWS 7                      /* upper edge of the box */
#define TITLE_ROW 103                   /* from here on: lower edge with the title */
#define MARGIN 9

static struct { NoticeId id; int w, h; bool small; } sMade;

static void make(NoticeId id, int a, int b)
{
    const NoticeText *t = &kNoticeText[id];
    char text[320];
    const char *s, *next;
    int lines = 0, w = BOX_W, h, y;
    snprintf(text, sizeof text, t->text[sLanguage], a, b);
    sPx = memalign(32, TEX_W * TEX_H * 2);
    sMade.id = NOTICE_NONE;
    if (sPx == NULL) return;
    memset(sPx, 0, TEX_W * TEX_H * 2);
    if (t->small) {
        w = text_width(text, text + strlen(text)) + 2 * MARGIN;
        if (w > TEX_W) w = TEX_W;
        h = 24;
        /* the box with its upper edge on both sides */
        for (y = 0; y < h; y++) {
            int from = y < TOP_ROWS ? y : y >= h - TOP_ROWS ? h - 1 - y : TOP_ROWS + (y - TOP_ROWS) * 60 / (h - TOP_ROWS);
            u16 *d = &sPx[y * TEX_W], inside = y > 0 ? d[w / 2 - TEX_W] : 0;
            box_row(y, from, w);
            for (int x = 0; x < w; x++) {
                if (d[x] == 0x8000) d[x] = 0;                       /* the shadow of the large box */
                else if (y >= h - TOP_ROWS && (d[x] >> 10 & 31) < 6 && (d[x] >> 5 & 31) > 8) d[x] = inside;    /* light blue */
            }
        }
        put_text(MARGIN - 1, 14, text, text + strlen(text));   /* the letters begin a pixel to the right, the shadow is gone */
    } else {
        for (s = text; *s != 0; s = next, lines++) line_end(s, w - 2 * MARGIN, &next);
        int body = 8 + lines * LINE, title = 128 - TITLE_ROW;
        if (body < 40) body = 40;
        if (body > TEX_H - title) body = TEX_H - title;
        h = body + title;
        for (y = 0; y < h; y++) {
            int from = y < TOP_ROWS ? y : y >= body ? TITLE_ROW + y - body
                     : TOP_ROWS + (y - TOP_ROWS) * (TITLE_ROW - TOP_ROWS) / (body - TOP_ROWS);
            box_row(y, from, w);
        }
        y = 14;
        for (s = text; *s != 0 && y < body; s = next, y += LINE) {
            const char *e = line_end(s, w - 2 * MARGIN, &next);
            put_text(MARGIN - 2, y, s, e);
        }
        y = body + 13;
        const char *q = kNoticeWord[NOTICE_WORD_TITLE][sLanguage];
        put_text(MARGIN - 2, y, q, q + strlen(q));
        /* the DS meaning: "B" has the picture of Dreamcast A and the other way round */
        int x = w - MARGIN - 2;
        const struct { int word, picture; } kFoot[2] = {
            { t->buttons == NOTICE_BUTTONS_OK ? NOTICE_WORD_OK : NOTICE_WORD_YES, P_A },
            { NOTICE_WORD_NO, P_B },
        };
        for (int i = 0; i < t->buttons; i++) {
            q = kNoticeWord[kFoot[i].word][sLanguage];
            x -= text_width(q, q + strlen(q));
            put_text(x, y, q, q + strlen(q));
            x -= 18;
            put_picture(x, y - 10, &sPicture[kFoot[i].picture]);
            x -= 8;
        }
    }
    pvr_txr_load(sPx, sVram, TEX_W * TEX_H * 2);
    free(sPx);
    sMade.id = id;
    sMade.w = w;
    sMade.h = h;
    sMade.small = t->small;
}

static NoticeId sShow;                  /* what notice_draw shows */

static void show(NoticeId id, int a, int b)
{
    static int lastA, lastB;
    if (!sReady) return;
    if (id != NOTICE_NONE && (id != sMade.id || a != lastA || b != lastB)) {
        pvr_wait_render_done();
        make(id, a, b);
        lastA = a;
        lastB = b;
    }
    sShow = id;
}

static bool in_race(void);

void notice_draw(void)
{
    if (sShow == NOTICE_NONE || sMade.id != sShow) return;
    static pvr_poly_hdr_t hdr;
    static bool compiled;
    if (!compiled) {
        pvr_poly_cxt_t c;
        pvr_poly_cxt_txr(&c, PVR_LIST_TR_POLY, PVR_TXRFMT_ARGB1555 | PVR_TXRFMT_NONTWIDDLED, TEX_W, TEX_H, sVram, PVR_FILTER_BILINEAR);
        c.gen.culling = PVR_CULLING_NONE;
        c.gen.fog_type = PVR_FOG_DISABLE;
        pvr_poly_compile(&hdr, &c);
        compiled = true;
    }
    bool race = sMade.small && in_race();
    float s = race ? RACE_STRIP_SCALE : sMade.small ? STRIP_SCALE : SCALE, w = sMade.w * s, h = sMade.h * s;
    float x = (float)(int)((640.0f - w) / 2), y = sMade.small ? STRIP_BOTTOM - h : (float)(int)((480.0f - h) / 2);
    if (race) {
        int page = dc_layout_page();
        static const float kBottom[] = { [DC_PAGE_HUD] = 376.0f, [DC_PAGE_SPLIT] = 389.0f, [DC_PAGE_TIMES] = 416.0f };
        x = page <= DC_PAGE_SPLIT ? RACE_STRIP_LEFT : RACE_STRIP_RIGHT - w;
        y = page == DC_PAGE_PAUSE ? RACE_STRIP_TOP : kBottom[page] - h;
    }
    else if (sMade.small) x = STRIP_RIGHT - (float)(int)w;
    y += GFX_TOP;
    float u = (float)sMade.w / TEX_W, v = (float)sMade.h / TEX_H;
    pvr_vertex_t q[4];
    for (int i = 0; i < 4; i++) {
        q[i] = (pvr_vertex_t){ .flags = i == 3 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX,
                               .x = i & 1 ? x + w : x, .y = i & 2 ? y + h : y, .z = DEPTH, .argb = 0xffffffff };
        q[i].u = i & 1 ? u : 0;
        q[i].v = i & 2 ? v : 0;
    }
    pvr_list_prim(PVR_LIST_TR_POLY, &hdr, sizeof hdr);
    pvr_list_prim(PVR_LIST_TR_POLY, q, sizeof q);
}

/* --- what to show ----------------------------------------------------------------------------------------- */

#define KEY_A 0x001
#define KEY_B 0x002
#define KEY_START 0x008
#define PAD_GRACE 5                     /* frames without an answer from a pad before anything happens */
#define SMALL_FRAMES 150

/* The parts of the game that matter here, read from its own objects. */
enum { WHERE_START, WHERE_MENU, WHERE_RACE };
extern u32 gMainLoop[];                 /* [3]: state, 2 = menus, 3 = race */
extern u8 *gRace;
extern u8 gUiSceneManager[];
int UiSceneManager_IsSceneLoaded(void *manager, u32 key);
int LocalSession_IsRace(void);
#define SCENE_TITLE 0x44507c14

static bool sStarted;                   /* the game runs */
static bool sHolding;

static int where(void)
{
    if (!sStarted) return WHERE_START;
    return gMainLoop[3] == 3 && gRace != NULL ? WHERE_RACE : WHERE_MENU;
}

static bool in_race(void) { return where() == WHERE_RACE; }

bool notice_at_title(void) { return sStarted && UiSceneManager_IsSceneLoaded(gUiSceneManager, SCENE_TITLE); }

/* One more picture without any progress of the game. */
static void still_frame(void)
{
    dc_frame_end();
    snd_vblank();
    input_poll();
    vmu_frame();
    if (input_reset_requested()) dc_soft_reset();
}

static void hold(bool on)
{
    if (sHolding == on) return;
    sHolding = on;
    input_hold(on);
    snd_mute(on);
}

/* Waits for an answer: true = yes or OK. */
static bool ask(NoticeId id, int a, int b, bool (*still)(void))
{
    bool yes = true;
    show(id, a, b);
    hold(true);
    for (;;) {
        still_frame();
        u16 pressed = input_pressed();
        bool question = kNoticeText[id].buttons == NOTICE_BUTTONS_YES_NO;
        if ((pressed & KEY_A) || ((pressed & KEY_START) && !question)) break;
        if ((pressed & KEY_B) && question) { yes = false; break; }
        if (still != NULL && !still()) break;
    }
    show(NOTICE_NONE, 0, 0);
    hold(false);
    return yes;
}

static bool disc_trouble(void)
{
    int t = dc_disc_trouble();
    if (t == DISC_OK) return false;
    hold(true);
    while ((t = dc_disc_trouble()) != DISC_OK) {
        show(t == DISC_OPEN ? NOTICE_DISC_OPEN : NOTICE_DISC_ERROR, 0, 0);
        still_frame();
    }
    show(NOTICE_NONE, 0, 0);
    hold(false);
    return true;
}

/* Returns true while the message about a pad is on the screen. */
static bool pad_trouble(void)
{
    static int away[2];
    int players = where() == WHERE_RACE && LocalSession_IsRace() ? 2 : 1, missing = -1;
    for (int i = 0; i < players; i++) {
        away[i] = input_connected(i) ? 0 : away[i] + 1;
        if (away[i] > PAD_GRACE && missing < 0) missing = i;
    }
    if (missing < 0) return false;
    show(NOTICE_PAD, missing + 1, 0);
    if (where() != WHERE_RACE) return true;
    hold(true);
    for (;;) {
        bool back = input_connected(missing);
        show(back ? NOTICE_PAD_BACK : NOTICE_PAD, missing + 1, 0);
        still_frame();
        if (back && (input_pressed_by(missing) & KEY_START)) break;
        if (dc_disc_trouble() != DISC_OK) break;
    }
    away[missing] = 0;
    show(NOTICE_NONE, 0, 0);
    hold(false);
    return false;
}

static bool still_removed(void) { return save_status() == SAVE_NO_CARD; }

static void save_trouble(void)
{
    static NoticeId waiting;
    static int a, b, small;
    static bool wasBad;
    int n1, n2;
    NoticeId id = save_event(&n1, &n2);
    if (id == NOTICE_SAVED) {
        waiting = NOTICE_NONE;
        if (wasBad) { show(NOTICE_SAVED, 0, 0); small = SMALL_FRAMES; }
        wasBad = false;
    } else if (id != NOTICE_NONE) {
        if (id != NOTICE_NOT_SAVED) {
            waiting = id;
            a = n1;
            b = n2;
        }
        wasBad = true;
        if (id == NOTICE_NOT_SAVED || where() == WHERE_RACE) {
            show(NOTICE_NOT_SAVED, 0, 0);
            small = SMALL_FRAMES;
        }
    }
    if (waiting != NOTICE_NONE && where() == WHERE_MENU) {
        NoticeId asked = waiting;
        waiting = NOTICE_NONE;
        small = 0;
        save_answer(asked, ask(asked, a, b, asked == NOTICE_REMOVED ? still_removed : NULL));
        return;
    }
    if (small == 0 && save_status() == SAVE_WRITING) {
        show(NOTICE_SAVING, 0, 0);
        small = 60;
    }
    if (small > 0 && --small == 0) {
        if (save_status() == SAVE_WRITING && sShow == NOTICE_SAVING) small = 1;
        else show(NOTICE_NONE, 0, 0);
    }
}

void notice_frame(void)
{
    static bool padMessage;
    sStarted = true;
    if (input_reset_requested()) dc_soft_reset();
    disc_trouble();
    bool pad = pad_trouble();
    if (padMessage && !pad && sShow == NOTICE_PAD) show(NOTICE_NONE, 0, 0);
    padMessage = pad;
    if (!pad && !dc_movie_is_open()) save_trouble();
}

static bool still_no_card(void) { return maple_enum_type(0, MAPLE_FUNC_MEMCARD) == NULL; }

void notice_at_start(void)
{
    int a = 0, b = 0;
    for (;;) {
        /* somebody has to be able to answer */
        for (int i = 0; i <= PAD_GRACE || !input_connected(0); i++) {
            if (i > PAD_GRACE) show(NOTICE_PAD, 1, 0);
            else if (save_event_waiting() == NOTICE_NONE && input_connected(0)) break;
            still_frame();
        }
        show(NOTICE_NONE, 0, 0);
        NoticeId id = save_event(&a, &b);
        if (id == NOTICE_NONE || id == NOTICE_SAVED) return;
        bool yes = ask(id, a, b, id == NOTICE_NO_VMU ? still_no_card : NULL);
        if (id == NOTICE_NO_VMU && !still_no_card()) {
            save_load();
            continue;
        }
        save_answer(id, yes);
    }
}

/* Waits until everything is on the card, with a picture. Gives up after 20 seconds. */
void notice_finish_saving(void)
{
    hold(true);
    for (int i = 0; i < 20 * 60 && save_flush(); i++) {
        if (save_status() == SAVE_WRITING) show(NOTICE_SAVING, 0, 0);
        still_frame();
    }
}
