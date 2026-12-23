#include <nitro/types.h>

typedef struct {
    u8 f0[8];
    u8 f8;
    u8 b9a : 2;
    u8 b9b : 1;
    u8 b9c : 5;
    u8 baa : 1;
    u8 bab : 1;
    u8 bac : 1;
    u8 bad : 1;
    u8 bae : 1;
    u8 baf : 1;
    u8 bag : 2;
    u8 fb;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
    u8 f10;
    u8 pad11[3];
    s32 f14;
} UnkBuf_0204ab0c;

typedef struct {
    u8 id;
    u8 pad1[3];
    UnkBuf_0204ab0c *bufs[2];
} UnkChan_0204ab0c;

typedef struct {
    u8 pad0[0x920];
    UnkChan_0204ab0c ch[4];
} UnkStruct_0204ab0c;

extern void *data_027e018c;
extern void *gRaceResults;
u8 *NetManager_GetSession(void *);
s32 RaceResults_GetWins(void *, u32);

static inline UnkBuf_0204ab0c *w56_getbuf(UnkStruct_0204ab0c *o, u32 i) {
    if (i < 4) {
        return o->ch[i].bufs[1];
    }
    return 0;
}

#pragma thumb on
void FrontEnd_ResetPlayers(UnkStruct_0204ab0c *o) {
    u32 i;
    for (i = 0; i < 4; i++) {
        volatile UnkBuf_0204ab0c *b = w56_getbuf(o, i);
        if (b != 0) {
            b->f0[0] = 0;
            b->f0[1] = 0;
            b->f0[2] = 0;
            b->f0[3] = 0;
            b->f0[4] = 0;
            b->f0[5] = 0;
            b->f0[6] = 0;
            b->f0[7] = 0;
            b->f8 = 3;
            b->b9a = 0;
            b->b9b = 0;
            b->b9c = 0;
            b->baa = 0;
            b->bab = 0;
            b->bac = 0;
            b->bad = 0;
            b->bae = 0;
            b->baf = 0;
            b->bag = 0;
            b->fb = 0;
            b->fc = 0;
            b->fd = 0;
            b->fe = 0;
            b->ff = 0;
            b->f10 = 0;
            b->f14 = 0;
            b->bag = NetManager_GetSession(data_027e018c)[0x46c];
            b->f14 = RaceResults_GetWins(gRaceResults, i);
        }
    }
}
#pragma thumb reset
