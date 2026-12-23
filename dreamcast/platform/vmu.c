/* Pictures for the screens of the memory cards (48 x 32 dots): race data of the player whose
 * controller holds the card, a moving road in the menus. All values come from the race objects of
 * the game. Players take turns, one picture every 6 frames, and only changed pictures are sent.
 * Sending only queues a transfer, so this never waits. */
#include <string.h>
#include "dc_platform.h"

#define PLAYERS 2
#define UPDATE_FRAMES 6
#define W 48
#define H 32

/* --- race data: offsets in the game structures (include/game/Race/Race.h, Racer/Racer.h) ---------- */

extern u8 *gRace, *gRacers[], *gGameData;

#define S32(p, o) (*(const s32 *)((p) + (o)))
#define RACE_RACER_COUNT 0x774
#define RACE_STATE 0x77c
#define RACE_COUNTDOWN 0x780                    /* 180 frames down to 0 */
#define RACE_TIMER 0x7c4                        /* frames left, 0 = no time limit */
#define RACER_MAX_BOOST 0x72c
#define RACER_CONTROLLER 0x834                  /* 0 = player of this console */
#define RACER_PICKUP_COUNT 0x878
#define RACER_HEALTH 0x8fc
#define RACER_BOOST 0x91c
#define RACER_PICKUP 0x938
#define RACER_ALL_STAR_TIMER 0x958
#define RACER_LAP_TIME 0xa98
#define RACER_BEST_LAP 0xaa0
#define RACER_RACE_TIME 0xaa8
#define RACER_LAPS_DONE 0xac0
#define RACER_FINISHED 0xacc
#define RACER_ELIMINATED 0xace
#define RACER_POSITION 0xb58
#define GAME_LAP_COUNT 0xb10                    /* 0 in modes without laps */

enum { PHASE_COUNTDOWN = 1, PHASE_RACING = 2, PHASE_FINISHED = 3 };

/* The structures appear and disappear while pictures go on: use only pointers into main memory. */
static bool valid(const void *p) { return ((u32)p & 3) == 0 && (u32)p >= 0x8c010000 && (u32)p < 0x8cff0000; }

static const u8 *find_racer(int player)
{
    if (!valid(gRace) || !valid(gGameData)) return NULL;
    s32 state = S32(gRace, RACE_STATE), count = S32(gRace, RACE_RACER_COUNT);
    if (state < PHASE_COUNTDOWN || state > PHASE_FINISHED || count < 1 || count > 8) return NULL;
    for (s32 i = 0; i < count; i++) {
        if (!valid(gRacers[i])) return NULL;
        if (S32(gRacers[i], RACER_CONTROLLER) == 0 && player-- == 0) return gRacers[i];
    }
    return NULL;
}

/* --- drawing: bit 7 of a byte is its left dot ------------------------------------------------------- */

static u8 sPic[H][W / 8] __attribute__((aligned(4)));

static void dot(int x, int y)
{
    if ((unsigned)x < W && (unsigned)y < H) sPic[y][x >> 3] |= 0x80 >> (x & 7);
}

static void box(int x, int y, int w, int h)
{
    for (int j = 0; j < h; j++) {
        for (int i = 0; i < w; i++) dot(x + i, y + j);
    }
}

static void invert(void)
{
    for (int y = 0; y < H; y++) {
        for (int i = 0; i < W / 8; i++) sPic[y][i] ^= 0xff;
    }
}

/* 3 x 5 dots, one octal digit per row from the top. */
static const u16 kDigits[10] = { 075557, 026227, 071747, 071717, 055711, 074717, 074757, 071122, 075757, 075717 };
static const u16 kLetters[26] = {
    025755, 065656, 034443, 065556, 074647, 074644, 034553, 055755, 072227, 011152, 055655, 044447, 057755,
    065555, 025552, 065644, 025563, 065655, 034216, 072222, 055557, 055552, 055775, 055255, 055222, 071247,
};

static u16 glyph(char c)
{
    if (c >= '0' && c <= '9') return kDigits[c - '0'];
    if (c >= 'A' && c <= 'Z') return kLetters[c - 'A'];
    switch (c) {
    case ':': return 002020;
    case '.': return 000002;
    case '/': return 011244;
    case '-': return 000700;
    case '!': return 022202;
    default: return 0;
    }
}

/* Returns the x position behind the text. */
static int text(int x, int y, int scale, const char *s)
{
    for (; *s != 0; s++, x += 4 * scale) {
        u16 g = glyph(*s);
        for (int i = 0; i < 15; i++) {
            if (g >> (14 - i) & 1) box(x + i % 3 * scale, y + i / 3 * scale, scale, scale);
        }
    }
    return x;
}

static void centred(int y, int scale, const char *s)
{
    text((W - (int)strlen(s) * 4 * scale + scale) / 2, y, scale, s);
}

static char *put_number(char *p, u32 v, int digits)
{
    for (int i = digits; i-- > 0; v /= 10) p[i] = (char)('0' + v % 10);
    p[digits] = 0;
    return p + digits;
}

/* m:ss.cc from frames of 1/60 s */
static const char *time_text(s32 frames)
{
    static char s[12];
    if (frames <= 0) return "-:--.--";
    u32 f = frames, minutes = f / 3600;
    if (minutes > 9) return "9:59.99";
    char *p = put_number(s, minutes, 1);
    *p++ = ':';
    p = put_number(p, f / 60 % 60, 2);
    *p++ = '.';
    put_number(p, f % 60 * 10 / 6, 2);
    return s;
}

static void time_row(int y, const char *label, s32 frames)
{
    text(0, y, 1, label);
    text(W - 27, y, 1, time_text(frames));
}

/* --- item symbols, 12 x 12 dots, bit 11 = left ---------------------------------------------------------- */

enum { I_BOOST, I_SHIELD, I_HORN, I_BULLET, I_ROCKET, I_GIANT, I_FLIP, I_MORTAR, I_MINE, I_SMOKE, I_STAR, I_COUNT };

static const u16 kIcon[I_COUNT][12] = {
    [I_BOOST] = { 0x000, 0xc60, 0x630, 0x318, 0x18c, 0x0c6, 0x0c6, 0x18c, 0x318, 0x630, 0xc60, 0x000 },
    [I_SHIELD] = { 0x060, 0x3fc, 0xf0f, 0x801, 0x861, 0x861, 0x9f9, 0x462, 0x462, 0x204, 0x198, 0x060 },
    [I_HORN] = { 0x002, 0x00e, 0x03a, 0x0e2, 0xf82, 0x802, 0x802, 0xf82, 0x4e2, 0x4ba, 0x78e, 0x002 },
    [I_BULLET] = { 0x000, 0x000, 0x000, 0xefc, 0xa06, 0xa03, 0xa03, 0xa06, 0xefc, 0x000, 0x000, 0x000 },
    [I_ROCKET] = { 0x00f, 0x01b, 0x033, 0x066, 0x3cc, 0x798, 0xcb0, 0x0e0, 0x4c0, 0x2c0, 0x9c0, 0x400 },
    [I_GIANT] = { 0x03f, 0x07f, 0x0e7, 0x3c7, 0x7ef, 0xfff, 0x9fe, 0x3fc, 0x5f8, 0xaf0, 0x4e0, 0xa40 },
    [I_FLIP] = { 0x040, 0x0c0, 0x1fc, 0x0c6, 0x042, 0x002, 0x400, 0x420, 0x630, 0x3f8, 0x030, 0x020 },
    [I_MORTAR] = { 0x005, 0x012, 0x034, 0x048, 0x1f0, 0x3f8, 0x6fc, 0x5fc, 0x7fc, 0x7fc, 0x3f8, 0x1f0 },
    [I_MINE] = { 0x060, 0x462, 0x2f4, 0x1f8, 0x36c, 0xfff, 0xfff, 0x36c, 0x1f8, 0x2f4, 0x462, 0x060 },
    [I_SMOKE] = { 0x000, 0x0e0, 0x31c, 0x402, 0x402, 0xc03, 0x801, 0x801, 0x666, 0x198, 0x000, 0x000 },
    [I_STAR] = { 0x060, 0x060, 0x0f0, 0x0f0, 0xfff, 0x7fe, 0x3fc, 0x1f8, 0x3fc, 0x39c, 0x70e, 0x402 },
};

/* PickupKind (include/game/Items/Pickup.h) -> symbol, -1 = nothing in hand */
static int icon_of(s32 kind)
{
    static const s8 kMap[] = { -1, I_BOOST, I_BOOST, I_SHIELD, I_HORN, I_BULLET, I_BULLET, I_ROCKET, I_ROCKET,
                               I_GIANT, I_FLIP, I_MORTAR, I_MORTAR, I_MINE, I_MINE, I_SMOKE, -1, -1, I_STAR, I_GIANT };
    if (kind >= 0 && kind < (s32)sizeof kMap) return kMap[kind];
    return kind >= 20 && kind <= 32 ? I_STAR : -1;
}

static void draw_icon(int x, int y, int icon)
{
    for (int i = 0; i < 144; i++) {
        if (kIcon[icon][i / 12] >> (11 - i % 12) & 1) dot(x + i % 12, y + i / 12);
    }
}

/* --- pages ---------------------------------------------------------------------------------------------------- */

typedef struct {
    const u8 *racer;                            /* of the last picture */
    s32 best;
    u32 flashUntil;                             /* frame number */
    bool sent;
    u8 last[H][W / 8];
    const maple_device_t *device;
} Screen;

static Screen sScreen[PLAYERS];
static u32 sFrame;

static void draw_place(int x, int y, int scale, s32 place)
{
    static const char *const kSuffix[] = { "TH", "ST", "ND", "RD" };
    char s[2] = { (char)('0' + (place > 0 && place < 10 ? place : 0)), 0 };
    x = text(x, y, scale, s);
    text(x - scale + 1, y, 1, kSuffix[place >= 1 && place <= 3 ? place : 0]);
}

static void draw_flag(int x, int y)
{
    box(x, y, 1, 14);
    for (int j = 0; j < 9; j++) {
        for (int i = 0; i < 12; i++) {
            if (((i / 3 + j / 3) & 1) == 0) dot(x + 1 + i, y + j);
        }
    }
}

static void draw_countdown(s32 frames)
{
    /* same steps as the picture on the TV */
    s32 passed = 180 - frames;
    centred(0, 1, "GET READY");
    if (passed >= 140) centred(11, 3, "GO!");
    else if (passed >= 5) centred(9, 4, passed < 50 ? "3" : passed < 95 ? "2" : "1");
}

static void draw_finish(const u8 *r)
{
    if (r[RACER_ELIMINATED]) {
        centred(4, 3, "OUT");
    } else {
        draw_flag(1, 1);
        draw_place(22, 1, 3, S32(r, RACER_POSITION));
    }
    time_row(20, "TIME", S32(r, RACER_RACE_TIME));
    time_row(27, "BEST", S32(r, RACER_BEST_LAP));
}

static void draw_race(const u8 *r)
{
    s32 laps = S32(gGameData, GAME_LAP_COUNT), lap = S32(r, RACER_LAPS_DONE) + 1;
    s32 timer = S32(gRace, RACE_TIMER), count = S32(r, RACER_PICKUP_COUNT);
    int icon = icon_of(S32(r, RACER_PICKUP));
    int page = sFrame / 120 % (timer > 0 ? 3 : 2);
    char s[8];

    draw_place(0, 0, 3, S32(r, RACER_POSITION));
    if (laps > 0) {
        if (lap < 1) lap = 1;
        if (lap > laps) lap = laps;
        put_number(put_number(s, lap, 1) + 1, laps, 1);
        s[1] = '/';
        text(20, 9, 1, "L");
        text(24, 9, 1, s);
    } else {
        for (s32 i = 0; i < S32(r, RACER_HEALTH) && i < 3; i++) box(20 + i * 4, 10, 3, 3);
    }
    if (icon >= 0) {
        draw_icon(36, 0, icon);
        if (count > 1 && count < 10) {
            put_number(s, count, 1);
            text(32, 1, 1, s);
        }
    }
    time_row(16, "LAP", S32(r, RACER_LAP_TIME));
    if (page == 0) time_row(22, "BEST", S32(r, RACER_BEST_LAP));
    else if (page == 1) time_row(22, "TIME", S32(r, RACER_RACE_TIME));
    else time_row(22, "LEFT", timer);

    /* bar: boost from drifting; all lit and blinking during an all-star move */
    s32 max = S32(r, RACER_MAX_BOOST), boost = S32(r, RACER_BOOST);
    int filled = max > 0 && boost > 0 ? (int)((float)boost * 46.0f / (float)max) : 0;
    if (S32(r, RACER_ALL_STAR_TIMER) > 0) filled = sFrame & 16 ? 46 : 0;
    box(0, 28, 48, 1);
    box(0, 31, 48, 1);
    box(0, 28, 1, 4);
    box(47, 28, 1, 4);
    box(1, 29, filled > 46 ? 46 : filled, 2);
}

/* A road to the horizon; the middle line moves. */
static void draw_idle(void)
{
    u32 step = sFrame / 6;
    int status = save_status();
    box(0, 13, W, 1);
    for (int y = 14; y < H; y++) {
        int half = 1 + (y - 13);
        int depth = 320 / (y - 12);             /* distance of this row */
        dot(23 - half, y);
        dot(24 + half, y);
        if (((depth + (int)step * 6) / 12 & 1) == 0) box(24 - (y - 13) / 8, y, 1 + (y - 13) / 6, 1);
    }
    if (status == SAVE_WRITING) centred(3, 1, "SAVING");
    else if (status == SAVE_FULL) centred(3, 1, "CARD FULL");
    else if (status == SAVE_OTHER) centred(3, 1, "OTHER SAVE");
    else if (status == SAVE_DAMAGED || status == SAVE_ERROR) centred(3, 1, "SAVE ERROR");
    else {
        /* hills that pass slowly */
        for (int x = 0; x < W; x++) {
            int p = (x + (int)(step / 8)) % 24, h = p < 12 ? p : 24 - p;
            dot(x, 12 - h * 2 / 3);
        }
    }
}

static void draw(Screen *s, const u8 *r)
{
    memset(sPic, 0, sizeof sPic);
    if (r != s->racer) {
        s->racer = r;
        s->flashUntil = sFrame;
        s->best = r != NULL ? S32(r, RACER_BEST_LAP) : 0;
    }
    if (r == NULL) {
        draw_idle();
        return;
    }
    s32 state = S32(gRace, RACE_STATE), best = S32(r, RACER_BEST_LAP);
    if (best != s->best) {
        if (best > 0 && (s->best <= 0 || best < s->best) && state != PHASE_COUNTDOWN) s->flashUntil = sFrame + 150;
        s->best = best;
    }
    if (state == PHASE_COUNTDOWN) {
        draw_countdown(S32(gRace, RACE_COUNTDOWN));
    } else if ((s32)(s->flashUntil - sFrame) > 0) {
        centred(3, 1, "BEST LAP!");
        centred(13, 1, time_text(best));
        draw_flag(3, 18);
        draw_flag(32, 18);
        if (sFrame & 16) invert();
    } else if (r[RACER_FINISHED] || r[RACER_ELIMINATED]) {
        draw_finish(r);
    } else {
        draw_race(r);
    }
}

static maple_device_t *find_screen(int player)
{
    maple_device_t *pad = maple_enum_type(player, MAPLE_FUNC_CONTROLLER);
    if (pad == NULL) return NULL;
    for (int unit = 1; unit < MAPLE_UNIT_COUNT; unit++) {
        maple_device_t *dev = maple_enum_dev(pad->port, unit);
        if (dev != NULL && (dev->info.functions & MAPLE_FUNC_LCD)) return dev;
    }
    return NULL;
}

void vmu_screen_init(void) { memset(sScreen, 0, sizeof sScreen); }

/* Once per frame. */
void vmu_frame(void)
{
    if (++sFrame % UPDATE_FRAMES != 0) return;
    int player = sFrame / UPDATE_FRAMES % PLAYERS;
    Screen *s = &sScreen[player];
    maple_device_t *dev = find_screen(player);
    if (dev == NULL) {
        s->device = NULL;
        return;
    }
    if (dev != s->device) {
        s->device = dev;
        s->sent = false;
    }
    draw(s, find_racer(player));
    if (s->sent && memcmp(s->last, sPic, sizeof sPic) == 0) return;
    /* the card sits upside down in the controller */
    if (vmu_draw_lcd_rotated(dev, sPic) == MAPLE_EOK) {
        memcpy(s->last, sPic, sizeof sPic);
        s->sent = true;
    }
}
