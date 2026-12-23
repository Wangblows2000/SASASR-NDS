/* Test aid, linked only when gen_build.py runs with DC_TEST=1: starts races from a block in memory
 * that play.py writes, lets the AI drive the player's racer, runs several updates per drawn frame
 * and keeps the state of all racers for the comparison with race_ds.py. */
#include <kos.h>
#include <malloc.h>
#include <string.h>
#include <nitro/types.h>

#define W(p, o) (*(volatile s32 *)((u8 *)(p) + (o)))
#define B(p, o) (*(volatile u8 *)((u8 *)(p) + (o)))

/* Offsets are used by race_dc.py. */
volatile struct {
    s32 cmd;            /* 00: 1 start a race with "setup", 2 load mission setup W(setup,0xcc) and start,
                         *     3 only collect the settings of all missions */
    u32 seed;           /* 04 */
    s32 updates;        /* 08: updates per drawn frame while racing, 0 = as the game */
    s32 trace;          /* 0c: fill dc_test_trace */
    s32 dumpFrom;       /* 10: fill dc_test_dump at this update */
    s32 autopilot;      /* 14: the AI drives local racers: 1 from the start, 0 no,
                         *     2 random buttons (the same in race_ds.py) */
    s32 tick;           /* 18: updates of this race */
    s32 races;          /* 1c: races started */
    s32 stopAt;         /* 20: go on to the next race at this update, 0 = never */
    s32 repeat;         /* 24: races still to run by themselves */
    s32 endDelay;       /* 28: updates after the finish until the next race */
    u32 fuzz;           /* 2c: random state of autopilot 2 */
    u32 keys;           /* 30: DS key bits of autopilot 2 */
    s32 finished;       /* 34: updates since the race is over */
    s32 vary;           /* 38: 1: every repeated race takes the next of the 24 tracks, 2: the next mission */
    s32 star;           /* 3c: each racer in turn has full all-star energy for this many updates */
    s32 unused[64];     /* 40 */
    u8 setup[0x13c];    /* 140 */
} __attribute__((aligned(32))) dc_test = { .endDelay = 120 };

#define DUMP_UPDATES 2
u8 dc_test_dump[DUMP_UPDATES][8][0x1000] __attribute__((aligned(32)));

u8 dc_test_missions[55][0x13c] __attribute__((aligned(32)));

/* State before each update: Race.state | racers << 8, two random states, camera, 8 words for each racer. */
#define TRACE_UPDATES 12000
s32 dc_test_trace[TRACE_UPDATES][6 + 8 * 8];

extern u8 *gGameData, *gRace, *gRacers[8], *gRaceResults, *gMissionResult;
extern u8 gMainLoop[], gHeaps[];
extern u32 gRandom[6], data_0211514c[6];
extern u8 *data_027e0060, *gScreenManager;
extern u32 sLastFrameTime;
extern void *gFrontEndParams;
void ScriptRace_LoadMission(void);
void GameData_ResetRaceSetup(void *);
void EntityManager_Update(void *);
void ScreenManager_Update(void *);
void UiVramQueue_FreeBuffers(void);
void MainLoop_SetNextState(s32);
extern void *gPad;
void Pad_Update(void *);

void __real_EntityManager_Update(void *);
void __real_MainLoop_RunFrame(void);
void __real_Race_Init(void *);
void __real_MainLoop_EnterState(s32);
void __real_Race_Update(void *);

static void seed(u32 *r, u32 s) {
    r[0] = s;
    r[1] = 0;
    r[2] = 0x6c078965;
    r[3] = 0x5d588b65;
    r[4] = 0x269ec3;
    r[5] = 0;
}

static int pending;

/* Only now is the old race gone: its objects read the settings when they are destroyed. */
void __wrap_MainLoop_EnterState(s32 state) {
    if (pending && state == 3) memcpy(gGameData + 0xacc, (void *)dc_test.setup, 0x13c);
    pending = 0;
    __real_MainLoop_EnterState(state);
}

static void start(void) {
    int c = dc_test.cmd;
    dc_test.cmd = 0;
    seed(gRandom, dc_test.seed);
    if (c == 3 || (dc_test.vary == 2 && gFrontEndParams)) {
        for (int m = 0; m < 55; m++) {
            GameData_ResetRaceSetup(gGameData);
            W(gGameData, 0xacc + 0xcc) = m;
            ScriptRace_LoadMission();
            memcpy(dc_test_missions[m], gGameData + 0xacc, 0x13c);
        }
        if (c == 3) return;
    }
    if (c == 2) {
        int m = W(dc_test.setup, 0xcc);
        GameData_ResetRaceSetup(gGameData);
        W(gGameData, 0xacc + 0xcc) = m;
        W(gGameData, 0xacc + 0xbc) = 0;
        if (gFrontEndParams) {
            ScriptRace_LoadMission();
            memcpy((void *)dc_test.setup, gGameData + 0xacc, 0x13c);
        }
    }
    pending = 1;
    dc_test.tick = dc_test.finished = 0;
    dc_test.races++;
    MainLoop_SetNextState(3);
}

static u32 checksum(const u8 *p, int n) {
    u32 h = 2166136261u;
    for (int i = 0; i < n; i += 4) h = (h ^ *(u32 *)(p + i)) * 16777619u;
    return h;
}

void __wrap_Race_Init(void *race) {
    struct mallinfo m = mallinfo();
    dbglog(DBG_INFO, "T init race %ld type %ld mission %ld track %ld/%ld heap %d (%d from system), game heaps %ld %ld\n", dc_test.races, W(gGameData, 0xb08), W(gGameData, 0xb98),
           W(gGameData, 0xb88), W(gGameData, 0xb8c), m.uordblks, m.arena, W(gHeaps, 4) - W(gHeaps, 0), W(gHeaps, 0x14) - W(gHeaps, 0x10));
    if (dc_test.races) {
        seed(gRandom, dc_test.seed);
        seed(data_0211514c, dc_test.seed);
    }
    dc_test.tick = dc_test.finished = 0;
    __real_Race_Init(race);
}

void __wrap_Race_Update(void *race) {
    int n = W(race, 0x774), t = dc_test.tick, i;
    if (dc_test.autopilot == 1 && t == 0) {
        for (i = 0; i < n; i++)
            if (W(gRacers[i], 0x834) == 0 && W(gRacers[i], 0x6a4)) {
                s32 c = W(gRacers[i], 0x6a0);
                W(gRacers[i], 0x6a0) = W(gRacers[i], 0x6a4);
                W(gRacers[i], 0x6a4) = c;
            }
    }
    if (dc_test.trace && t < TRACE_UPDATES) {
        s32 *k = dc_test_trace[t], cam = W(race, 0x48);
        *k++ = W(race, 0x77c) | n << 8;
        *k++ = gRandom[0];
        *k++ = data_0211514c[0];
        for (i = 0; i < 3; i++) *k++ = W(cam, 0x28 + 4 * i);
        for (i = 0; i < n; i++) {
            u8 *r = gRacers[i];
            static const u16 field[7] = { 0x44, 4, 8, 12, 0x8c4, 0xb50, 0x938 };
            for (int j = 0; j < 7; j++) *k++ = W(r, field[j]);
            *k++ = checksum(r + 0x9dc, 0xc0);
        }
    }
    if (dc_test.dumpFrom && t >= dc_test.dumpFrom && t < dc_test.dumpFrom + DUMP_UPDATES && n < 8) {
        u8 *d = dc_test_dump[t - dc_test.dumpFrom][7];          /* the camera manager and its current camera */
        memcpy(d, (void *)W(race, 0x48), 0x100);
        memcpy(d + 0x100, (void *)W(W(race, 0x48), 0x1c), 0x100);
    }
    if (dc_test.dumpFrom && t >= dc_test.dumpFrom && t < dc_test.dumpFrom + DUMP_UPDATES)
        for (i = 0; i < n; i++) {
            u8 *d = dc_test_dump[t - dc_test.dumpFrom][i];
            memcpy(d, gRacers[i], 0xc74);
            memcpy(d + 0xc74, (void *)W(gRacers[i], W(gRacers[i], 0x834) ? 0x6a0 : 0x6a4), 0xb4);
            memcpy(d + 0xd28, (void *)W(gRacers[i], 0x764), 0x120);     /* RacerAnimator and AnimPlayer */
            s32 model = W(gRacers[i], B(gRacers[i], 0xc50) ? 0xc4c : 0x40);
            if (model) memcpy(d + 0xe48, (void *)W(model, 0x10), 0xb0);
        }
    dc_test.tick++;
    __real_Race_Update(race);
    if (W(race, 0x77c) == 3 && !dc_test.finished++) {
        dbglog(DBG_INFO, "T end race %ld update %d\n", dc_test.races, t);
        for (i = 0; i < n; i++)
            dbglog(DBG_INFO, "T racer %d char %ld pos %ld laps %ld time %ld fin %d elim %d\n", i, W(gRacers[i], 0x83c), W(gRacers[i], 0xb58),
                   W(gRacers[i], 0xac0), W(gRacers[i], 0xaa8), B(gRacers[i], 0xacc), B(gRacers[i], 0xace));
    }
    if (dc_test.finished == 60) {       /* what the race left behind, compared by race_cmp.py --final */
        memcpy(&dc_test_dump[0][0][0], gGameData, 0x1490);
        memcpy(&dc_test_dump[0][0][0x1490], gRaceResults, 0x368);
        memcpy(&dc_test_dump[0][0][0x1490 + 0x368], gMissionResult, 0x14);
    }
    if (dc_test.repeat && ((dc_test.stopAt && t >= dc_test.stopAt) || dc_test.finished > dc_test.endDelay)) {
        dc_test.repeat--;
        dc_test.seed++;
        if (dc_test.vary == 2) {
            memcpy((void *)dc_test.setup, dc_test_missions[(W(dc_test.setup, 0xcc) + 1) % 55], 0x13c);
        } else if (dc_test.vary) {
            s32 k = W(dc_test.setup, 0xbc) * 3 + W(dc_test.setup, 0xc0) + 1;
            W(dc_test.setup, 0xbc) = k % 24 / 3;
            W(dc_test.setup, 0xc0) = k % 3;
        }
        dc_test.cmd = 1;
    }
}

/* Buttons for the physics comparison. The pad fields count the updates a button is held. */
void __wrap_EntityManager_Update(void *m) {
    static const u8 field[12] = { 0x00, 0x04, 0x14, 0x10, 0x28, 0x24, 0x2c, 0x30, 0x08, 0x0c, 0x18, 0x1c };
    static s32 held[12];
    if (dc_test.races) {        /* effects use the same random numbers while drawing: a known state for each update */
        gRandom[0] = dc_test.seed + dc_test.tick * 0x9e3779b9;
        gRandom[1] = gRandom[0] ^ 0x5bd1e995;
    }
    if (dc_test.star && W(gRace, 0x774) > 0)
        W(gRacers[dc_test.tick / dc_test.star % W(gRace, 0x774)], 0x928) = 10000;
    if (dc_test.autopilot == 1 && W(gRace, 0x77c) == 1)         /* closes the text before a mission */
        W(gPad, 0) = dc_test.tick % 32 == 0;
    if (dc_test.autopilot == 2) {
        int t = dc_test.tick;
        if (t == 0) dc_test.fuzz = dc_test.seed, dc_test.keys = 0, memset(held, 0, sizeof held);
        if (t % 16 == 0) {
            u32 r = dc_test.fuzz = dc_test.fuzz * 1103515245 + 12345, k = dc_test.keys & 0x30;
            r >>= 8;
            if (r & 15) k |= 1;
            else k |= 2;
            if ((r >> 4 & 3) != 3) k = (k & ~0x30) | (r >> 4 & 3) << 4;
            if ((r >> 6 & 3) == 0) k |= 0x100;
            if ((r >> 8 & 3) == 0) k |= 0x800;
            if ((r >> 10 & 7) == 0) k |= 0x400;
            if ((r >> 13 & 7) == 0) k |= 0x200;
            if ((r >> 16 & 7) == 0) k |= 0x40;
            else if ((r >> 16 & 7) == 1) k |= 0x80;
            dc_test.keys = k;
        }
        for (int i = 0; i < 12; i++) W(gPad, field[i]) = held[i] = dc_test.keys >> i & 1 ? held[i] + 1 : 0;
        if (t < 170) W(gPad, 0) = t % 16 + 1;
    }
    __real_EntityManager_Update(m);
}

void __wrap_MainLoop_RunFrame(void) {
    if (dc_test.cmd)
        start();
    else if (W(gMainLoop, 0xc) == 3 && dc_test.updates) {
        for (int i = 1; i < dc_test.updates && !gMainLoop[2] && !dc_test.cmd; i++) {
            UiVramQueue_FreeBuffers();
            Pad_Update(gPad);
            ScreenManager_Update(gScreenManager);
            __wrap_EntityManager_Update(data_027e0060);
            __wrap_Race_Update(gRace);
        }
        sLastFrameTime = 0;
        gMainLoop[0] = 0;
        if (gMainLoop[2] || dc_test.cmd) return;
    }
    __real_MainLoop_RunFrame();
}

/* The game waits for ever when a file cannot be read; say which one. */
int __real_FileReader_LoadById(void *reader, u32 *id, int text, int compressed);
int __wrap_FileReader_LoadById(void *reader, u32 *id, int text, int compressed) {
    int ok = __real_FileReader_LoadById(reader, id, text, compressed);
    if (!ok) {
        struct mallinfo m = mallinfo();
        dbglog(DBG_INFO, "T load failed: file %lx %ld, text %d, compressed %d, reader %lx %lx %lx %lx, heap %d of %d\n", id[0], id[1], text, compressed,
               W(reader, 0), W(reader, 4), W(reader, 8), W(reader, 12), m.uordblks, m.arena);
    }
    return ok;
}
