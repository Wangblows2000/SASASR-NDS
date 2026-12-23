#include <nitro/types.h>
#include "base.h"

typedef struct Random Random;
typedef struct UnkG_w13 UnkG_w13;

struct Random {
    /* 000 */ u64 x;
    /* 008 */ u64 mul;
    /* 010 */ u64 add;
};

struct UnkG_w13 {
    u8 pad[0xadc];
    u32 fadc;
    u32 fae0;
    u8 padae4[0x28];
    s32 n;
    u8 padb10[0x14];
    u32 flags[8];
    u32 vals[8];
    u32 extra[8];
};

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

#pragma thumb on
extern UnkG_w13 *gGameData;
extern Random gRandom;
void ScriptRace_AddRandomAiRacer(void) {
    u32 buf[20];
    UnkG_w13 *g;
    s32 cnt;
    s32 v;
    BOOL ok;
    s32 i;
    u32 r;
    s32 n;
    g = gGameData;
    cnt = 0;
    for (v = 0; v < 20; v++) {
        ok = TRUE;
        for (i = 0; i < g->n; i++) {
            if (v == g->vals[i]) {
                ok = FALSE;
                break;
            }
        }
        if (ok) {
            buf[cnt] = v;
            cnt++;
        }
    }
    r = Rand32_w13(&gRandom, cnt);
    n = gGameData->n;
    gGameData->flags[n] = 1;
    gGameData->vals[n] = buf[r];
    gGameData->n++;
}
#pragma thumb reset
