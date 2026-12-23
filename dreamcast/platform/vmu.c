/* Pictures for the screens of the memory cards (48 x 32 dots): race data of the player whose
 * controller holds the card, the picture of the DS menu elsewhere. All values come from the race objects of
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
#define RACER_BOOST_TIME_3 0x728                /* drift frames for the strongest boost */
#define RACER_MAX_BOOST 0x72c
#define RACER_CONTROLLER 0x834                  /* 0 = player of this console */
#define RACER_IS_DRIFTING 0x85a
#define RACER_DRIFT_TIME 0x85c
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

/* --- pictures of the game in black and white (dreamcast/tools/vmu_art.py) --------------------------------- */

enum { I_BOOST, I_SHIELD, I_HORN, I_BULLET, I_ROCKET, I_GIANT, I_FLIP, I_MORTAR, I_MINE, I_SMOKE, I_STAR, I_DETONATOR,
       I_COUNT };
#define ITEM_H 15

static struct {                                 /* bit 7 of a byte is its left dot */
    u8 face[32][4];
    u8 item[I_COUNT][ITEM_H][2];
} sArt;

static void picture(int x, int y, const u8 *bits, int w, int h)
{
    for (int i = 0; i < w * h; i++) {
        if (bits[i >> 3] << (i & 7) & 0x80) dot(x + i % w, y + i / w);
    }
}

/* PickupKind (include/game/Items/Pickup.h) -> symbol, -1 = nothing in hand */
static int icon_of(s32 kind)
{
    static const s8 kMap[] = { -1, I_BOOST, I_BOOST, I_SHIELD, I_HORN, I_BULLET, I_BULLET, I_ROCKET, I_ROCKET,
                               I_GIANT, I_FLIP, I_MORTAR, I_MORTAR, I_MINE, I_MINE, I_SMOKE, -1, -1, I_STAR, I_DETONATOR };
    if (kind >= 0 && kind < (s32)sizeof kMap) return kMap[kind];
    return kind >= 20 && kind <= 32 ? I_STAR : -1;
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
        text(11, 9, 1, "L");
        text(15, 9, 1, s);
    } else {
        for (s32 i = 0; i < S32(r, RACER_HEALTH) && i < 3; i++) box(12 + i * 4, 10, 3, 3);
    }
    if (icon >= 0) {
        picture(32, 0, sArt.item[icon][0], 16, ITEM_H);
        if (count > 1 && count < 10) {
            put_number(s, count, 1);
            text(28, 1, 1, s);
        }
    }
    time_row(16, "LAP", S32(r, RACER_LAP_TIME));
    if (page == 0) time_row(22, "BEST", S32(r, RACER_BEST_LAP));
    else if (page == 1) time_row(22, "TIME", S32(r, RACER_RACE_TIME));
    else time_row(22, "LEFT", timer);

    /* bar: fills during a drift, then what is left of the boost; blinks during an all-star move */
    bool drifting = r[RACER_IS_DRIFTING] != 0;
    s32 max = S32(r, drifting ? RACER_BOOST_TIME_3 : RACER_MAX_BOOST);
    s32 boost = S32(r, drifting ? RACER_DRIFT_TIME : RACER_BOOST);
    int filled = max > 0 && boost > 0 ? (int)((float)boost * 46.0f / (float)max) : 0;
    if (S32(r, RACER_ALL_STAR_TIMER) > 0) filled = sFrame & 16 ? 46 : 0;
    box(0, 28, 48, 1);
    box(0, 31, 48, 1);
    box(0, 28, 1, 4);
    box(47, 28, 1, 4);
    box(1, 29, filled > 46 ? 46 : filled, 2);
}

/* Outside a race. */
static void draw_idle(void)
{
    static const char *const kLine[][2] = {
        [SAVE_WRITING] = { "SAVE", "" }, [SAVE_NO_CARD] = { "", "" }, [SAVE_FULL] = { "CARD", "FULL" },
        [SAVE_OTHER] = { "OTHER", "SAVE" }, [SAVE_DAMAGED] = { "SAVE", "BAD" }, [SAVE_UNFORMATTED] = { "BAD", "CARD" },
        [SAVE_ERROR] = { "SAVE", "ERROR" },
    };
    int status = save_status();
    bool message = status != SAVE_OK && status != SAVE_NO_CARD;
    picture(message ? 16 : 8, 0, sArt.face[0], 32, 32);
    if (!message) return;
    for (int i = 0; i < 2; i++) text(0, 1 + 6 * i, 1, kLine[status][i]);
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
        centred(10, 1, time_text(best));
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
    maple_device_t *pad = input_pad(player);
    if (pad == NULL) return NULL;
    for (int unit = 1; unit < MAPLE_UNIT_COUNT; unit++) {
        maple_device_t *dev = maple_enum_dev(pad->port, unit);
        if (dev != NULL && (dev->info.functions & MAPLE_FUNC_LCD)) return dev;
    }
    return NULL;
}

/* After the file system. */
void vmu_screen_init(void)
{
    DcFile f;
    memset(sScreen, 0, sizeof sScreen);
    if (dc_file_open(&f, "vmu_lcd.bin")) dc_file_read(&f, &sArt, sizeof sArt);
}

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
