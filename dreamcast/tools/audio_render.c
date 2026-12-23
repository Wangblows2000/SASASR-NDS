/* Host helper of convert_audio.py, built as a shared library.
 *
 * 1. dcs_render: plays an SSEQ with its SBNK and SWAR like the original ARM7 sound driver
 *    (same update rate, envelope, LFO, sweep, voice allocation), but mixes in floating point
 *    at the output rate with windowed-sinc interpolation.
 * 2. dcs_encode: AICA 4-bit ADPCM encoder with a beam search. For loops it also searches an
 *    ending whose decoder state equals the state before the loop start, so that the AICA can
 *    jump back without a click or a drift.
 */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t u8;
typedef int8_t s8;
typedef uint16_t u16;
typedef int16_t s16;
typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;

#define CPU_CLOCK 33513982.0
#define TIMER_CLOCK (CPU_CLOCK / 2)
#define DRIVER_PERIOD (64.0 * 2728.0 / CPU_CLOCK) /* seconds between two driver updates */
#define TEMPO_BASE 240                            /* driver updates per tick at tempo 1 */
#define ENV_SILENT (-723 * 128)                   /* 0.1 dB, 7 fraction bits */
#define NUM_VOICES 16
#define NUM_TRACKS 16
#define NUM_VARS 32

/* ---- file access --------------------------------------------------------------------------- */

typedef struct { const u8 *p; u32 size; } Blob;

static u32 rd8(Blob b, u32 o) { return o < b.size ? b.p[o] : 0; }
static u32 rd16(Blob b, u32 o) { return rd8(b, o) | rd8(b, o + 1) << 8; }
static u32 rd32(Blob b, u32 o) { return rd16(b, o) | rd16(b, o + 2) << 16; }

/* ---- waves ----------------------------------------------------------------------------------- */

#define TAPS 32
#define PHASES 512
#define PAD 64

typedef struct {
    float *data;      /* PAD zeros, samples, then PAD more (loop continuation or zeros) */
    s32 loop_start;
    s32 end;          /* one-shot: length, loop: end of the (unrolled) loop */
    int loop;
    double rate;
} Wave;

static const int kImaIndex[8] = { -1, -1, -1, -1, 2, 4, 6, 8 };
static int sImaStep[89];

static void ima_init(void) {
    static const s16 table[89] = {
        7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66,
        73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449,
        494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272,
        2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442,
        11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767 };
    for (int i = 0; i < 89; i++) sImaStep[i] = table[i];
}

static int wave_load(Wave *w, Blob swar, u32 index) {
    memset(w, 0, sizeof(*w));
    if (index >= rd32(swar, 0x38)) return 0;
    u32 o = rd32(swar, 0x3c + 4 * index);
    int format = rd8(swar, o), loop = rd8(swar, o + 1);
    u32 timer = rd16(swar, o + 4), ls = rd16(swar, o + 6), ln = rd32(swar, o + 8);
    u32 d = o + 12;
    s32 n, start;
    s16 *pcm;

    switch (format) {
    case 0:
        n = (ls + ln) * 4; start = ls * 4;
        pcm = calloc(n + 1, 2);
        for (s32 i = 0; i < n; i++) pcm[i] = (s16)(rd8(swar, d + i) << 8);
        break;
    case 1:
        n = (ls + ln) * 2; start = ls * 2;
        pcm = calloc(n + 1, 2);
        for (s32 i = 0; i < n; i++) pcm[i] = (s16)rd16(swar, d + 2 * i);
        break;
    default: {
        s32 value = (s16)rd16(swar, d), idx = rd16(swar, d + 2) & 0x7f;
        n = (s32)(ls + ln - 1) * 8; start = (s32)(ls - 1) * 8;
        if (n < 0) n = 0;
        if (start < 0) start = 0;
        if (idx > 88) idx = 88;
        pcm = calloc(n + 1, 2);
        for (s32 i = 0; i < n; i++) {
            u32 c = rd8(swar, d + 4 + (i >> 1));
            c = (i & 1) ? c >> 4 : c & 15;
            s32 st = sImaStep[idx], diff = st >> 3;
            if (c & 1) diff += st >> 2;
            if (c & 2) diff += st >> 1;
            if (c & 4) diff += st;
            value += (c & 8) ? -diff : diff;
            if (value > 32767) value = 32767;
            if (value < -32767) value = -32767;
            idx += kImaIndex[c & 7];
            if (idx < 0) idx = 0;
            if (idx > 88) idx = 88;
            pcm[i] = (s16)value;
        }
        break;
    }
    }
    if (n <= 0 || timer == 0) { free(pcm); return 0; }
    s32 len = n;
    if (loop && n > start) {                      /* unroll short loops so the filter can span them */
        s32 period = n - start;
        s32 times = (4 * PAD + period - 1) / period;
        len = start + period * times;
    } else {
        loop = 0;
    }
    w->data = calloc(len + 2 * PAD, sizeof(float));
    for (s32 i = 0; i < len + PAD; i++) {
        s32 s = i;
        if (s >= n) {
            if (!loop) continue;
            s = start + (s - start) % (n - start);
        }
        w->data[PAD + i] = pcm[s] / 32768.0f;
    }
    free(pcm);
    w->loop = loop;
    w->loop_start = start;
    w->end = len;
    w->rate = TIMER_CLOCK / timer;
    return 1;
}

/* Kaiser-windowed sinc, one table per cutoff step. */
#define NUM_CUTOFFS 40
static float *sSinc[NUM_CUTOFFS];

static double bessel_i0(double x) {
    double s = 1, t = 1;
    for (int k = 1; k < 40; k++) { t *= (x / (2 * k)) * (x / (2 * k)); s += t; }
    return s;
}

/* step: source samples per output sample */
static const float *sinc_table(double step) {
    int c = 0;                                    /* cutoff = 2^(-c/8) of the source Nyquist rate */
    if (step > 1) c = (int)ceil(8 * log2(step));
    if (c >= NUM_CUTOFFS) c = NUM_CUTOFFS - 1;
    if (!sSinc[c]) {
        double cut = 0.97 * pow(2, -c / 8.0), beta = 8.0;
        float *t = malloc(sizeof(float) * TAPS * (PHASES + 1));
        for (int p = 0; p <= PHASES; p++) {
            double sum = 0;
            for (int i = 0; i < TAPS; i++) {
                double x = i - (TAPS / 2 - 1) - (double)p / PHASES;
                double r = x / (TAPS / 2);
                double win = fabs(r) >= 1 ? 0 : bessel_i0(beta * sqrt(1 - r * r)) / bessel_i0(beta);
                double v = fabs(x) < 1e-9 ? cut : sin(M_PI * cut * x) / (M_PI * x);
                t[p * TAPS + i] = (float)(v * win);
                sum += v * win;
            }
            for (int i = 0; i < TAPS; i++) t[p * TAPS + i] /= (float)sum;
        }
        sSinc[c] = t;
    }
    return sSinc[c];
}

/* ---- driver state ------------------------------------------------------------------------------ */

enum { ENV_ATTACK, ENV_DECAY, ENV_SUSTAIN, ENV_RELEASE };
enum { WAVE_PCM, WAVE_PSG, WAVE_NOISE };

typedef struct { u8 target, speed, depth, range; u16 delay; u16 delay_count, count; } Lfo;

typedef struct Track Track;

typedef struct {
    int active, kind;
    Track *track;                                 /* owner, NULL after it let go of the note */
    const Wave *wave;
    double pos;
    int duty;
    u32 noise;
    double wave_rate;
    u8 key, root_key, velocity, env_state;
    s32 length;                                   /* ticks, -1: until released from outside */
    s32 env;
    s32 attack, decay, sustain, release;
    int init_pan, user_pan, pan_range;
    s32 user_vol, user_pitch;
    Lfo lfo;
    s32 sweep_pitch, sweep_len, sweep_count;
    int auto_sweep;
    int prio;
    /* mixer */
    int fresh;                                    /* set until the first mixed update */
    double start_delay;                           /* seconds into the update */
    float gain_l, gain_r, next_l, next_r;
    double step, next_step;
    s32 hw_vol;                                   /* last volume for the stealing rule */
} Voice;

typedef struct { float l, r, dl, dr; int left; Voice v; } Ghost; /* 2 ms fade-out of a cut voice */

struct Track {
    int open, note_wait, tie, porta, note_finish_wait, cond, muted;
    u32 pc;
    s32 wait;
    u32 call[3];
    u8 loop_count[3];
    int depth;
    int program, volume, expression, pitch_bend, bend_range, pan, transpose, prio;
    int porta_key, porta_time, sweep;
    int env[4];
    Lfo mod;
    /* loop detection */
    s64 *visited;                                 /* tick+1 at which each byte was first executed */
    s64 loop_from, loop_to;
};

typedef struct {
    double rate;
    Blob seq, bank, swar;
    u32 base;
    Wave *waves;
    u32 num_waves;
    Track tracks[NUM_TRACKS];
    Voice voices[NUM_VOICES];
    Ghost ghosts[NUM_VOICES * 2];
    s16 vars[NUM_VARS];
    int tempo, master_volume, player_prio;
    u32 voice_mask;
    s64 tick;
    double tick_time;                             /* time of the next sequence tick */
    double now;                                   /* time of the tick that is executed */
    double update_time;                           /* start of the current driver update */
    u32 rand;
    int notes, dropped, stolen;
} Player;

/* SNDi_DecibelSquareTable: 40*log10(v/127) dB in 0.1 dB, floor -723 */
static s32 db_square(int v) {
    if (v <= 0) return -723;
    if (v > 127) v = 127;
    s32 r = (s32)lrint(400.0 * log10(v / 127.0));
    return r < -723 ? -723 : r;
}

static s32 decay_rate(int v) {
    if (v == 127) return 0xffff;
    if (v == 126) return 0x3c00;
    if (v < 50) return 2 * v + 1;
    return 0x1e00 / (126 - v);
}

static s32 attack_rate(int v) {
    static const u8 fast[19] = { 0, 1, 5, 14, 26, 38, 51, 63, 73, 84, 92, 100, 109, 116, 123, 127, 132, 137, 143 };
    return v < 109 ? 255 - v : fast[127 - v];
}

static u32 calc_random(Player *p) {
    p->rand = p->rand * 1664525u + 1013904223u;
    return p->rand >> 16;
}

static void cut_voice(Player *p, Voice *v) {
    for (int i = 0; i < NUM_VOICES * 2; i++) {
        Ghost *g = &p->ghosts[i];
        if (g->left == 0) {
            g->v = *v;
            g->left = (int)(p->rate * 0.002);
            g->l = v->gain_l; g->r = v->gain_r;
            g->dl = -v->gain_l / g->left; g->dr = -v->gain_r / g->left;
            break;
        }
    }
    v->active = 0;
    v->track = NULL;
}

static Voice *alloc_voice(Player *p, u32 mask, int prio) {
    static const u8 order[NUM_VOICES] = { 4, 5, 6, 7, 2, 0, 3, 1, 8, 9, 10, 11, 14, 12, 15, 13 };
    Voice *best = NULL;
    mask &= p->voice_mask;
    for (int i = 0; i < NUM_VOICES; i++) {
        Voice *v = &p->voices[order[i]];
        if (!(mask >> order[i] & 1)) continue;
        int vp = v->active ? v->prio : 0, vv = v->active ? v->hw_vol : -100000;
        if (!best) { best = v; continue; }
        int bp = best->active ? best->prio : 0, bv = best->active ? best->hw_vol : -100000;
        if (vp > bp || (vp == bp && vv >= bv)) continue;
        best = v;
    }
    if (!best) return NULL;
    if (best->active) {
        if (prio < best->prio) return NULL;
        p->stolen++;
        cut_voice(p, best);
    }
    memset(best, 0, sizeof(*best));
    best->active = 1;
    best->prio = prio;
    return best;
}

/* Finds the 10-byte instrument parameter record for a key. */
static int find_instrument(Player *p, int program, int key, u8 out[10], int *type) {
    Blob b = p->bank;
    if (program < 0 || (u32)program >= rd32(b, 0x38)) return 0;
    u32 e = rd32(b, 0x3c + 4 * program), o = e >> 8;
    int t = e & 0xff;
    if (t == 0) return 0;
    if (t < 16) {
        *type = t;
    } else if (t == 16) {
        int lo = rd8(b, o), hi = rd8(b, o + 1);
        if (key < lo || key > hi) return 0;
        o += 2 + (key - lo) * 12;
        *type = rd16(b, o);
        o += 2;
    } else if (t == 17) {
        int i = 0;
        while (i < 8 && key > (int)rd8(b, o + i)) i++;
        if (i == 8) return 0;
        o += 8 + i * 12;
        *type = rd16(b, o);
        o += 2;
    } else {
        return 0;
    }
    for (int i = 0; i < 10; i++) out[i] = (u8)rd8(b, o + i);
    return 1;
}

static void play_note(Player *p, Track *t, int key, int vel, s32 len) {
    Voice *v = NULL;
    p->notes++;
    if (t->tie) {
        for (int i = 0; i < NUM_VOICES; i++)
            if (p->voices[i].active && p->voices[i].track == t) { v = &p->voices[i]; break; }
        if (v) { v->key = (u8)key; v->velocity = (u8)vel; }
    }
    if (!v) {
        u8 in[10];
        int type;
        u32 mask;
        if (!find_instrument(p, t->program, key, in, &type)) return;
        switch (type) {
        case 1: case 4: mask = 0xffff; break;
        case 2: mask = 0x3f00; break;
        case 3: mask = 0xc000; break;
        default: return;
        }
        v = alloc_voice(p, mask, p->player_prio + t->prio);
        if (!v) { p->dropped++; return; }
        v->length = t->tie ? -1 : len;
        if (type == 1) {
            u32 w = in[0] | in[1] << 8;
            if (w >= p->num_waves || !p->waves[w].data) { v->active = 0; return; }
            v->kind = WAVE_PCM;
            v->wave = &p->waves[w];
            v->wave_rate = v->wave->rate;
        } else if (type == 2) {
            v->kind = WAVE_PSG;
            v->duty = in[0] & 7;
            v->wave_rate = TIMER_CLOCK / 8006.0;
        } else {
            v->kind = WAVE_NOISE;
            v->noise = 0x7fff;
            v->wave_rate = TIMER_CLOCK / 8006.0;
        }
        v->key = (u8)key;
        v->root_key = type == 1 ? in[4] : 69;
        v->velocity = (u8)vel;
        v->attack = attack_rate(in[5]);
        v->decay = decay_rate(in[6]);
        v->sustain = in[7];
        if (in[8] == 0xff) { v->length = -1; v->release = 0; } else { v->release = decay_rate(in[8]); }
        v->init_pan = in[9] - 0x40;
        v->pan_range = 127;
        v->env = ENV_SILENT;
        v->env_state = ENV_ATTACK;
        v->track = t;
        v->fresh = 1;
        v->start_delay = p->now - p->update_time;
        if (v->start_delay < 0) v->start_delay = 0;
    }
    if (t->env[0] != 0xff) v->attack = attack_rate(t->env[0]);
    if (t->env[1] != 0xff) v->decay = decay_rate(t->env[1]);
    if (t->env[2] != 0xff) v->sustain = t->env[2];
    if (t->env[3] != 0xff) v->release = decay_rate(t->env[3]);
    v->sweep_pitch = t->sweep;
    if (t->porta) v->sweep_pitch += (t->porta_key - key) << 6;
    if (t->porta_time == 0) {
        v->sweep_len = len;
        v->auto_sweep = 0;
    } else {
        v->sweep_len = (s32)(((s64)t->porta_time * t->porta_time * abs(v->sweep_pitch)) >> 11);
        v->auto_sweep = 1;
    }
    v->sweep_count = 0;
}

static void release_track(Player *p, Track *t) {
    for (int i = 0; i < NUM_VOICES; i++) {
        Voice *v = &p->voices[i];
        if (v->active && v->track == t) { v->env_state = ENV_RELEASE; v->prio = 1; v->track = NULL; }
    }
}

/* ---- sequence ------------------------------------------------------------------------------------ */

enum { ARG_U8, ARG_S16, ARG_VLV, ARG_RANDOM, ARG_VAR };

static u32 fetch8(Player *p, Track *t) { return rd8(p->seq, t->pc++); }
static u32 fetch16(Player *p, Track *t) { u32 v = rd16(p->seq, t->pc); t->pc += 2; return v; }
static u32 fetch24(Player *p, Track *t) { u32 v = fetch16(p, t); return v | fetch8(p, t) << 16; }

static s32 read_arg(Player *p, Track *t, int natural, int forced) {
    switch (forced >= 0 ? forced : natural) {
    case ARG_U8: return fetch8(p, t);
    case ARG_S16: return fetch16(p, t);
    case ARG_VLV: {
        u32 v = 0, b;
        do { b = fetch8(p, t); v = v << 7 | (b & 0x7f); } while ((b & 0x80) && t->pc < p->seq.size);
        return (s32)v;
    }
    case ARG_RANDOM: {
        s32 lo = (s16)fetch16(p, t), hi = (s16)fetch16(p, t);
        return lo + (s32)((calc_random(p) * (u32)(hi - lo + 1)) >> 16);
    }
    default: return p->vars[fetch8(p, t) & (NUM_VARS - 1)];
    }
}

static void jump_to(Player *p, Track *t, u32 target) {
    s64 seen = target < p->seq.size ? t->visited[target] : 0;
    if (target < t->pc && seen && t->loop_from < 0) {
        t->loop_to = seen - 1;
        t->loop_from = p->tick;
    }
    t->pc = target;
}

static int track_tick(Player *p, int index) {
    Track *t = &p->tracks[index];
    int busy = 0;
    for (int i = 0; i < NUM_VOICES; i++) {
        Voice *v = &p->voices[i];
        if (!v->active || v->track != t) continue;
        busy = 1;
        if (v->length > 0) v->length--;
        if (!v->auto_sweep && v->sweep_count < v->sweep_len) v->sweep_count++;
    }
    if (t->note_finish_wait) {
        if (busy) return 1;
        t->note_finish_wait = 0;
    }
    if (t->wait > 0 && --t->wait > 0) return 1;

    int guard = 100000;
    while (t->wait == 0 && !t->note_finish_wait) {
        if (--guard == 0 || t->pc >= p->seq.size) return 0;
        if (!t->visited[t->pc]) t->visited[t->pc] = p->tick + 1;
        int forced = -1, run = 1;
        u32 cmd = fetch8(p, t);
        if (cmd == 0xa2) { run = t->cond; cmd = fetch8(p, t); }
        if (cmd == 0xa0) { forced = ARG_RANDOM; cmd = fetch8(p, t); }
        else if (cmd == 0xa1) { forced = ARG_VAR; cmd = fetch8(p, t); }

        if (cmd < 0x80) {
            u32 vel = fetch8(p, t);
            s32 len = read_arg(p, t, ARG_VLV, forced);
            int key = (int)cmd + t->transpose;
            if (!run) continue;
            key = key < 0 ? 0 : key > 127 ? 127 : key;
            if (!t->muted) play_note(p, t, key, vel, len > 0 ? len : -1);
            t->porta_key = key;
            if (t->note_wait) { t->wait = len; if (len == 0) t->note_finish_wait = 1; }
            continue;
        }
        switch (cmd & 0xf0) {
        case 0x80: {
            s32 a = read_arg(p, t, ARG_VLV, forced);
            if (!run) break;
            if (cmd == 0x80) t->wait = a;
            else if (cmd == 0x81) t->program = a & 0xffff;
            break;
        }
        case 0x90:
            if (cmd == 0x93) {
                u32 n = fetch8(p, t), o = fetch24(p, t);
                if (run && n < NUM_TRACKS && n != (u32)index) { p->tracks[n].open = 1; p->tracks[n].pc = p->base + o; }
            } else if (cmd == 0x94) {
                u32 o = fetch24(p, t);
                if (run) jump_to(p, t, p->base + o);
            } else if (cmd == 0x95) {
                u32 o = fetch24(p, t);
                if (run && t->depth < 3) { t->call[t->depth++] = t->pc; t->pc = p->base + o; }
            }
            break;
        case 0xb0: {
            u32 var = fetch8(p, t) & (NUM_VARS - 1);
            s32 a = (s16)read_arg(p, t, ARG_S16, forced);
            s16 *x = &p->vars[var];
            if (!run) break;
            switch (cmd) {
            case 0xb0: *x = (s16)a; break;
            case 0xb1: *x += (s16)a; break;
            case 0xb2: *x -= (s16)a; break;
            case 0xb3: *x = (s16)(*x * a); break;
            case 0xb4: if (a) *x = (s16)(*x / a); break;
            case 0xb5: *x = (s16)(a >= 0 ? *x << a : *x >> -a); break;
            case 0xb6: {
                int neg = a < 0;
                s32 r = (s32)((calc_random(p) * (u32)((neg ? -a : a) + 1)) >> 16);
                *x = (s16)(neg ? -r : r);
                break;
            }
            case 0xb8: t->cond = *x == a; break;
            case 0xb9: t->cond = *x >= a; break;
            case 0xba: t->cond = *x > a; break;
            case 0xbb: t->cond = *x <= a; break;
            case 0xbc: t->cond = *x < a; break;
            case 0xbd: t->cond = *x != a; break;
            }
            break;
        }
        case 0xc0:
        case 0xd0: {
            s32 a = read_arg(p, t, ARG_U8, forced) & 0xff;
            if (!run) break;
            switch (cmd) {
            case 0xc0: t->pan = a - 0x40; break;
            case 0xc1: t->volume = a; break;
            case 0xc2: p->master_volume = a; break;
            case 0xc3: t->transpose = (s8)a; break;
            case 0xc4: t->pitch_bend = (s8)a; break;
            case 0xc5: t->bend_range = a; break;
            case 0xc6: t->prio = a; break;
            case 0xc7: t->note_wait = a; break;
            case 0xc8: t->tie = a; release_track(p, t); break;
            case 0xc9: t->porta_key = a + t->transpose; t->porta = 1; break;
            case 0xca: t->mod.depth = (u8)a; break;
            case 0xcb: t->mod.speed = (u8)a; break;
            case 0xcc: t->mod.target = (u8)a; break;
            case 0xcd: t->mod.range = (u8)a; break;
            case 0xce: t->porta = a; break;
            case 0xcf: t->porta_time = a; break;
            case 0xd0: t->env[0] = a; break;
            case 0xd1: t->env[1] = a; break;
            case 0xd2: t->env[2] = a; break;
            case 0xd3: t->env[3] = a; break;
            case 0xd4: if (t->depth < 3) { t->call[t->depth] = t->pc; t->loop_count[t->depth++] = (u8)a; } break;
            case 0xd5: t->expression = a; break;
            }
            break;
        }
        case 0xe0: {
            s32 a = (s16)read_arg(p, t, ARG_S16, forced);
            if (!run) break;
            if (cmd == 0xe0) t->mod.delay = (u16)a;
            else if (cmd == 0xe1) p->tempo = a;
            else if (cmd == 0xe3) t->sweep = a;
            break;
        }
        case 0xf0:
            if (cmd == 0xfe) { t->pc += 2; break; }
            if (!run) break;
            if (cmd == 0xfc) {
                if (t->depth == 0) break;
                int d = t->depth - 1;
                if (t->loop_count[d] == 0) { jump_to(p, t, t->call[d]); break; }
                if (--t->loop_count[d] == 0) { t->depth--; break; }
                t->pc = t->call[d];
            } else if (cmd == 0xfd) {
                if (t->depth) t->pc = t->call[--t->depth];
            } else if (cmd == 0xff) {
                return 0;
            }
            break;
        }
    }
    return 1;
}

static s32 lfo_step(Lfo *l) {
    s32 value = 0;
    if (l->depth != 0 && l->delay_count >= l->delay)
        value = (s32)lrint(127.0 * sin(2 * M_PI * (l->count >> 8) / 128.0)) * l->depth * l->range;
    if (l->delay_count < l->delay) {
        l->delay_count++;
    } else {
        u32 c = (u32)l->count + ((u32)l->speed << 6);
        l->count = (u16)(c % 0x8000);
    }
    return value;
}

/* Copies the track parameters to its voices and starts the release of finished notes. */
static void update_track_voices(Player *p, Track *t) {
    s32 vol = db_square(p->master_volume) + db_square(t->volume) + db_square(t->expression);
    s32 pitch = t->pitch_bend * (t->bend_range << 6) / 128;
    for (int i = 0; i < NUM_VOICES; i++) {
        Voice *v = &p->voices[i];
        if (!v->active || v->track != t) continue;
        if (v->env_state != ENV_RELEASE) {
            v->user_vol = vol;
            v->user_pitch = pitch;
            v->user_pan = t->pan;
            v->lfo.target = t->mod.target;
            v->lfo.speed = t->mod.speed;
            v->lfo.depth = t->mod.depth;
            v->lfo.range = t->mod.range;
            v->lfo.delay = t->mod.delay;
            if (v->length == 0) { v->prio = 1; v->env_state = ENV_RELEASE; v->track = NULL; }
        }
    }
}

static void update_voice(Player *p, Voice *v) {
    switch (v->env_state) {
    case ENV_ATTACK: {
        /* the fastest rates reach zero within one update */
        v->env = -((-v->env * v->attack) >> 8);
        if (v->env == 0) v->env_state = ENV_DECAY;
        break;
    }
    case ENV_DECAY: {
        s32 level = db_square(v->sustain) * 128;
        v->env -= v->decay;
        if (v->env <= level) { v->env = level; v->env_state = ENV_SUSTAIN; }
        break;
    }
    case ENV_RELEASE:
        v->env -= v->release;
        break;
    }
    s32 vol = db_square(v->velocity) + (v->env >> 7) + v->user_vol;
    s32 pitch = (v->key - v->root_key) * 64 + v->user_pitch;
    if (v->sweep_pitch != 0 && v->sweep_count < v->sweep_len) {
        pitch += (s32)((s64)v->sweep_pitch * (v->sweep_len - v->sweep_count) / v->sweep_len);
        if (v->auto_sweep) v->sweep_count++;
    }
    double fvol = vol, fpitch = pitch, fpan = v->init_pan + v->user_pan;
    s32 lfo = lfo_step(&v->lfo);
    switch (v->lfo.target) {
    case 0: fpitch += lfo * 64 / 16384.0; break;
    case 1: fvol += lfo * 60 / 16384.0; break;
    case 2: fpan += lfo * 64 / 16384.0; break;
    }
    if (v->env_state == ENV_RELEASE && vol <= -723) {
        cut_voice(p, v);
        return;
    }
    v->hw_vol = vol;
    double g = fvol <= -723 ? 0 : pow(10, (fvol > 0 ? 0 : fvol) / 200.0);
    fpan += 64;
    if (fpan < 0) fpan = 0;
    if (fpan >= 127) fpan = 128;
    v->next_l = (float)(g * (128 - fpan) / 128);
    v->next_r = (float)(g * fpan / 128);
    v->next_step = v->wave_rate * pow(2, fpitch / 768.0) / p->rate;
}

/* ---- mixer ---------------------------------------------------------------------------------------- */

static int voice_sample(Voice *v, float *out, const float *sinc, double step) {
    if (v->kind == WAVE_PCM) {
        const Wave *w = v->wave;
        s32 i = (s32)v->pos;
        double f = (v->pos - i) * PHASES;
        int ph = (int)f;
        float a = (float)(f - ph), s = 0;
        const float *c = sinc + ph * TAPS, *d = w->data + PAD + i - (TAPS / 2 - 1);
        for (int k = 0; k < TAPS; k++) s += d[k] * (c[k] + a * (c[k + TAPS] - c[k]));
        *out = s;
        v->pos += step;
        if (w->loop) {
            while (v->pos >= w->end + TAPS / 2) v->pos -= w->end - w->loop_start;
        } else if (v->pos >= w->end + TAPS / 2) {
            return 0;
        }
        return 1;
    }
    if (v->kind == WAVE_PSG) {
        double ph = v->pos - 8 * floor(v->pos / 8);
        *out = v->duty == 7 || ph < 7 - v->duty ? -1.0f : 1.0f;
        v->pos += step;
        return 1;
    }
    for (v->pos += step; v->pos >= 1; v->pos -= 1) {
        u32 bit = v->noise & 1;
        v->noise >>= 1;
        if (bit) v->noise ^= 0x6000;
        v->duty = bit;
    }
    *out = v->duty ? -1.0f : 1.0f;
    return 1;
}

static void mix(Player *p, float *out, int count) {
    for (int i = 0; i < NUM_VOICES; i++) {
        Voice *v = &p->voices[i];
        if (!v->active) continue;
        int first = 0;
        if (v->fresh) {
            first = (int)(v->start_delay * p->rate + 0.5);
            if (first >= count) first = count - 1;
            v->gain_l = v->next_l; v->gain_r = v->next_r; v->step = v->next_step;
            v->fresh = 0;
        }
        int n = count - first;
        float gl = v->gain_l, gr = v->gain_r;
        float dl = (v->next_l - gl) / n, dr = (v->next_r - gr) / n;
        double step = v->step, ds = (v->next_step - step) / n;
        const float *sinc = sinc_table(step > v->next_step ? step : v->next_step);
        for (int k = first; k < count; k++) {
            float s;
            int go = voice_sample(v, &s, sinc, step);
            out[2 * k] += s * gl;
            out[2 * k + 1] += s * gr;
            gl += dl; gr += dr; step += ds;
            if (!go) { v->active = 0; v->track = NULL; break; }
        }
        v->gain_l = v->next_l; v->gain_r = v->next_r; v->step = v->next_step;
    }
    for (int i = 0; i < NUM_VOICES * 2; i++) {
        Ghost *g = &p->ghosts[i];
        if (g->left == 0) continue;
        const float *sinc = sinc_table(g->v.step);
        for (int k = 0; k < count && g->left > 0; k++, g->left--) {
            float s;
            if (!voice_sample(&g->v, &s, sinc, g->v.step)) { g->left = 0; break; }
            out[2 * k] += s * g->l;
            out[2 * k + 1] += s * g->r;
            g->l += g->dl; g->r += g->dr;
        }
    }
}

typedef struct {
    double loop_start, loop_end;                  /* seconds, loop_end 0: the piece ends */
    double end;                                   /* seconds of music without the tail */
    int notes, dropped, stolen, looping_tracks, open_tracks, uneven;
    int tempo;
} RenderInfo;

/* Renders at most max_frames stereo frames. passes: how often the loop body is played.
 * out may be NULL to get the timing only. Returns the number of frames. */
long dcs_render(const u8 *seq, u32 seq_size, const u8 *bank, u32 bank_size, const u8 *swar, u32 swar_size,
                double rate, u32 voice_mask, double passes, float *out, long max_frames, RenderInfo *info) {
    Player *p = calloc(1, sizeof(*p));
    long frames = 0;
    double end_time = -1, tail_until = -1;
    ima_init();
    p->rate = rate;
    p->seq = (Blob){ seq, seq_size };
    p->bank = (Blob){ bank, bank_size };
    p->swar = (Blob){ swar, swar_size };
    p->base = rd32(p->seq, 0x18);
    p->tempo = 120;
    p->master_volume = 127;
    p->player_prio = 64;
    p->voice_mask = voice_mask;
    p->rand = 0x12345678;
    for (int i = 0; i < NUM_VARS; i++) p->vars[i] = -1;
    p->num_waves = rd32(p->swar, 0x38);
    p->waves = calloc(p->num_waves + 1, sizeof(Wave));
    for (u32 i = 0; i < p->num_waves; i++) wave_load(&p->waves[i], p->swar, i);
    for (int i = 0; i < NUM_TRACKS; i++) {
        Track *t = &p->tracks[i];
        t->note_wait = 1;
        t->volume = t->expression = 127;
        t->bend_range = 2;
        t->prio = 64;
        t->mod.speed = 16;
        t->mod.range = 1;
        t->porta_key = 60;
        t->env[0] = t->env[1] = t->env[2] = t->env[3] = 0xff;
        t->loop_from = t->loop_to = -1;
        t->visited = calloc(seq_size + 1, sizeof(s64));
    }
    p->tracks[0].open = 1;
    p->tracks[0].pc = p->base;
    memset(info, 0, sizeof(*info));

    double *tick_times = malloc(sizeof(double) * 4000000);
    s64 loop_a = -1, loop_b = -1;
    for (s64 update = 0; frames < max_frames; update++) {
        double t0 = update * DRIVER_PERIOD, t1 = t0 + DRIVER_PERIOD;
        p->update_time = t0;
        while (p->tick_time < t1) {
            int alive = 0, looped = 1, any = 0;
            if (end_time >= 0) break;
            p->now = p->tick_time;
            if (p->tick < 4000000) tick_times[p->tick] = p->now;
            for (int i = 0; i < NUM_TRACKS; i++) {
                Track *t = &p->tracks[i];
                if (!t->open) continue;
                if (!track_tick(p, i)) { t->open = 0; release_track(p, t); continue; }
                alive = 1;
                any = 1;
                if (t->loop_from < 0) looped = 0;
            }
            if (!alive) end_time = p->now;
            if (any && looped && loop_b < 0) {
                /* All running tracks have jumped back once: take the longest loop. */
                for (int i = 0; i < NUM_TRACKS; i++) {
                    Track *t = &p->tracks[i];
                    if (!t->open) continue;
                    if (t->loop_from - t->loop_to > loop_b - loop_a) { loop_a = t->loop_to; loop_b = t->loop_from; }
                }
                for (int i = 0; i < NUM_TRACKS; i++) {
                    Track *t = &p->tracks[i];
                    if (!t->open) continue;
                    info->looping_tracks++;
                    if (t->loop_to > loop_a) info->uneven |= 1;
                    if ((loop_b - loop_a) % (t->loop_from - t->loop_to ? t->loop_from - t->loop_to : 1)) info->uneven |= 2;
                }
                if (loop_a < 0 || loop_a >= loop_b) { loop_a = 0; }
                info->loop_start = tick_times[loop_a];
                info->loop_end = tick_times[loop_b];
            }
            p->tick++;
            p->tick_time += TEMPO_BASE * DRIVER_PERIOD / (p->tempo > 0 ? p->tempo : 1);
        }
        for (int i = 0; i < NUM_TRACKS; i++) update_track_voices(p, &p->tracks[i]);
        for (int i = 0; i < NUM_VOICES; i++) if (p->voices[i].active) update_voice(p, &p->voices[i]);

        long until = (long)floor(t1 * rate);
        int count = (int)(until - frames);
        if (until > max_frames) count = (int)(max_frames - frames);
        if (count > 0) {
            if (out) {
                memset(out + 2 * frames, 0, sizeof(float) * 2 * count);
                mix(p, out + 2 * frames, count);
            }
            frames += count;
        }
        if (info->loop_end > 0 && t1 > info->loop_start + passes * (info->loop_end - info->loop_start)) break;
        if (end_time >= 0) {
            int sounding = 0;
            for (int i = 0; i < NUM_VOICES; i++) sounding |= p->voices[i].active;
            if (tail_until < 0) tail_until = end_time + 8;
            if ((!sounding && out) || t1 > tail_until) break;
        }
    }
    info->end = end_time >= 0 ? end_time : info->loop_end;
    info->notes = p->notes;
    info->dropped = p->dropped;
    info->stolen = p->stolen;
    info->tempo = p->tempo;
    for (int i = 0; i < NUM_TRACKS; i++) { info->open_tracks += p->tracks[i].open; free(p->tracks[i].visited); }
    for (u32 i = 0; i < p->num_waves; i++) free(p->waves[i].data);
    free(p->waves);
    free(tick_times);
    free(p);
    return frames;
}

/* ---- AICA ADPCM ------------------------------------------------------------------------------------- */

#define STEP_MIN 127
#define STEP_MAX 24576
static const int kScale[8] = { 230, 230, 230, 230, 307, 409, 512, 614 };

typedef struct { s32 value, step; } AdpcmState;


/* Returns 0 for codes on whose saturation decoders might disagree. */
static inline int adpcm_apply(AdpcmState *s, int code) {
    s32 d = (s->step * (2 * (code & 7) + 1)) >> 3;
    if (d > 32767) return 0;
    s->value += (code & 8) ? -d : d;
    if (s->value > 32767 || s->value < -32768) return 0;
    s->step = (s->step * kScale[code & 7]) >> 8;
    if (s->step < STEP_MIN) s->step = STEP_MIN;
    if (s->step > STEP_MAX) s->step = STEP_MAX;
    return 1;
}

void dcs_decode(const u8 *codes, long n, s16 *out) {
    AdpcmState s = { 0, STEP_MIN };
    for (long i = 0; i < n; i++) {
        s32 d = (s.step * (2 * (codes[i] & 7) + 1)) >> 3;
        if (d > 32767) d = 32767;
        s.value += (codes[i] & 8) ? -d : d;
        if (s.value > 32767) s.value = 32767;
        if (s.value < -32768) s.value = -32768;
        s.step = (s.step * kScale[codes[i] & 7]) >> 8;
        if (s.step < STEP_MIN) s.step = STEP_MIN;
        if (s.step > STEP_MAX) s.step = STEP_MAX;
        out[i] = (s16)s.value;
    }
}

/* The cost of a path is the energy of its error after this filter. It counts errors in the treble more,
 * so the noise moves from there, where the music is soft, to the bass, where the music hides it, and
 * above 16 kHz. */
static const float sShape1 = -0.1f, sShape2 = 0.6375f; /* zeros at 0.75 and -0.85 */

typedef struct { AdpcmState s; float e1, e2; double cost; int parent, code; } Node; /* e1, e2: last errors */

static int node_cmp(const void *a, const void *b) {
    double x = ((const Node *)a)->cost, y = ((const Node *)b)->cost;
    return x < y ? -1 : x > y;
}

static inline void add_error(Node *q, s32 target) {
    float e = (float)(target - q->s.value), w = e - sShape1 * q->e1 - sShape2 * q->e2;
    q->cost += w * w;
    q->e2 = q->e1;
    q->e1 = e;
}

/* Expands every beam state by its best codes and keeps the `width` cheapest different states. */
static int beam_step(const Node *beam, int n, s32 target, Node *next, int width, Node *tmp, int spread) {
    int m = 0;
    for (int i = 0; i < n; i++) {
        s32 want = target - (s32)lrintf(sShape1 * beam[i].e1 + sShape2 * beam[i].e2);
        s32 diff = want - beam[i].s.value;
        int sign = diff < 0 ? 8 : 0;
        s32 mag = diff < 0 ? -diff : diff;
        int k = (int)(((s64)mag * 4) / beam[i].s.step);
        for (int c = k - spread; c <= k + spread; c++) {
            Node q = beam[i];
            int code = c < 0 ? ((-c - 1) | (sign ^ 8)) : (c > 7 ? 7 : c) | sign;
            if (c > 7 && c != k - spread && k - spread < 7) continue;
            if (!adpcm_apply(&q.s, code)) continue;
            add_error(&q, target);
            q.parent = i;
            q.code = code;
            tmp[m++] = q;
        }
    }
    if (m == 0) {                                 /* only possible at full scale: take any legal code */
        for (int i = 0; i < n; i++)
            for (int code = 0; code < 16; code++) {
                Node q = beam[i];
                if (!adpcm_apply(&q.s, code)) continue;
                add_error(&q, target);
                q.parent = i; q.code = code;
                tmp[m++] = q;
            }
    }
    /* small beams: insertion into a sorted list, large beams: sort */
    int count = 0;
    if (width <= 16) {
        for (int i = 0; i < m; i++) {
            Node *q = &tmp[i];
            int same = -1;
            if (count == width && q->cost >= next[count - 1].cost) continue;
            for (int j = 0; j < count; j++)
                if (next[j].s.value == q->s.value && next[j].s.step == q->s.step) { same = j; break; }
            if (same >= 0) {
                if (next[same].cost <= q->cost) continue;
                memmove(&next[same], &next[same + 1], sizeof(Node) * (count - same - 1));
                count--;
            }
            if (count == width) count--;
            int j = count;
            while (j > 0 && next[j - 1].cost > q->cost) { next[j] = next[j - 1]; j--; }
            next[j] = *q;
            count++;
        }
    } else {
        qsort(tmp, m, sizeof(Node), node_cmp);
        static _Thread_local u32 table[1 << 13];
        memset(table, 0, sizeof(table));
        for (int i = 0; i < m && count < width; i++) {
            u32 h = ((u32)tmp[i].s.value * 2654435761u ^ (u32)tmp[i].s.step * 40503u) >> 19;
            int dup = 0;
            while (table[h]) {
                Node *q = &next[table[h] - 1];
                if (q->s.value == tmp[i].s.value && q->s.step == tmp[i].s.step) { dup = 1; break; }
                h = (h + 1) & ((1 << 13) - 1);
            }
            if (dup) continue;
            next[count++] = tmp[i];
            table[h] = count;
        }
    }
    double base = next[0].cost;
    for (int i = 0; i < count; i++) next[i].cost -= base;
    return count;
}

#define BEAM 16 /* the parent index has 4 bits */
#define WIDE 2048

static void encode_from(const s16 *pcm, long n, AdpcmState start, u8 *codes) {
    Node a[BEAM], b[BEAM], tmp[BEAM * 16];
    Node *cur = a, *nxt = b;
    int count = 1;
    u8 *back = malloc((size_t)n * BEAM);
    a[0] = (Node){ .s = start };
    for (long i = 0; i < n; i++) {
        count = beam_step(cur, count, pcm[i], nxt, BEAM, tmp, 1);
        for (int j = 0; j < count; j++) back[i * BEAM + j] = (u8)(nxt[j].parent << 4 | nxt[j].code);
        Node *t = cur; cur = nxt; nxt = t;
    }
    int k = 0;
    for (long i = n - 1; i >= 0; i--) {
        u8 v = back[i * BEAM + k];
        codes[i] = v & 15;
        k = v >> 4;
    }
    free(back);
}

/* Encodes n samples of one channel to one code per byte. With loop_len > 0 the end is replaced so
 * that the state after sample n-1 equals the state after sample n-1-loop_len; pcm must repeat with
 * that period over the last `window` samples. Returns 1 on success, 0 if no exact ending exists. */
int dcs_encode(const s16 *pcm, long n, long loop_len, long window, u8 *codes) {
    AdpcmState s0 = { 0, STEP_MIN };
    encode_from(pcm, n, s0, codes);
    if (loop_len <= 0) return 1;

    long w0 = n - window;
    AdpcmState *path = malloc(sizeof(AdpcmState) * window); /* target state after each sample */
    AdpcmState s = s0, start = s0;
    for (long i = 0; i < n; i++) {
        if (i == w0) start = s;
        adpcm_apply(&s, codes[i]);
        long k = i - (w0 - loop_len);
        if (k >= 0 && k < window) path[k] = s;
    }
    Node *cur = malloc(sizeof(Node) * WIDE), *nxt = malloc(sizeof(Node) * WIDE), *tmp = malloc(sizeof(Node) * WIDE * 16);
    u32 *back = malloc(sizeof(u32) * WIDE * (size_t)window);
    int count = 1, found = 0;
    cur[0] = (Node){ .s = start };
    for (long i = 0; i < window && !found; i++) {
        count = beam_step(cur, count, pcm[w0 + i], nxt, WIDE, tmp, 1);
        for (int j = 0; j < count; j++) back[i * WIDE + j] = (u32)nxt[j].parent << 4 | (u32)nxt[j].code;
        Node *t = cur; cur = nxt; nxt = t;
        for (int j = 0; j < count; j++) {
            if (cur[j].s.value != path[i].value || cur[j].s.step != path[i].step) continue;
            int k = j;
            for (long q = i; q >= 0; q--) {
                u32 v = back[q * WIDE + k];
                codes[w0 + q] = v & 15;
                k = v >> 4;
            }
            for (long q = i + 1; q < window; q++) codes[w0 + q] = codes[w0 + q - loop_len];
            found = 1;
            break;
        }
    }
    free(path); free(cur); free(nxt); free(tmp); free(back);
    return found;
}
