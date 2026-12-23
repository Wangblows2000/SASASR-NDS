#include <nitro/types.h>
#include "w13/rand.h"

#define ABS_02028d84(x) ((x) < 0 ? -(x) : (x))
#define MAX_02028d84(a, b) ((a) >= (b) ? (a) : (b))

typedef struct { fx32 x, y, z; } Vec_02028d84;

typedef struct {
    u8 pad0[0x28];
    Vec_02028d84 pos;
} Cam_02028d84;

typedef struct {
    u8 pad0[0x48];
    Cam_02028d84 *f48;
} G_02028d84;

typedef struct {
    u32 f0;
    Vec_02028d84 pos;
    u8 pad10[0x83c - 0x10];
    s32 f83c;
    u8 pad840[0xb94 - 0x840];
    u32 fb94;
    u8 padb98[1];
    u8 fb99;
    u8 padb9a[2];
    u8 fb9c;
} Obj_02028d84;

typedef struct { const char *name; u8 pad[0x14]; } Ent_02028d84;

extern G_02028d84 *gRace;
extern UnkRand_w13 gRandom;
extern Ent_02028d84 data_02106144[];
extern u32 data_02105ed0[];
extern u32 data_02105f50[];
extern const char data_02106464[];
extern void *gAudioManager;

u32 AudioUtil_Rand(void);
void AudioUtil_SNPrintf(char *buf, s32 n, const char *fmt, ...);
void AudioManager_QueueSpeech(void *a, char *buf);

#pragma thumb on

static inline BOOL IsTwl_02028d84(void)
{
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

static inline BOOL Near_02028d84(G_02028d84 *g, Obj_02028d84 *o)
{
    Cam_02028d84 *c = g->f48;
    fx32 x;
    fx32 z;
    fx32 y;
    fx32 dx;
    fx32 dy;
    fx32 dz;
    fx32 d;
    if (c != NULL) {
        x = c->pos.x;
        y = c->pos.y;
        z = c->pos.z;
        dx = ABS_02028d84(x - o->pos.x);
        dy = ABS_02028d84(y - o->pos.y);
        dz = ABS_02028d84(z - o->pos.z);
        d = MAX_02028d84(dx, MAX_02028d84(dy, dz));
        if (d > 0x7d0000)
            return FALSE;
    }
    return TRUE;
}

void Racer_PlayAttackVoice(Obj_02028d84 *o, Obj_02028d84 *other)
{
    char buf2[0x40];
    char buf[0x40];
    G_02028d84 *g;

    if (!IsTwl_02028d84()) {
        g = gRace;
        if (!Near_02028d84(g, o))
            return;
        if (other != NULL && Rand32_w13(&gRandom, 100) < 50) {
            u8 n;
            const char *name;
            if (IsTwl_02028d84())
                return;
            if (!Near_02028d84(g, other))
                return;
            n = other->fb99;
            if (n == 0)
                return;
            name = data_02106144[other->f83c].name;
            AudioUtil_SNPrintf(buf, 0x3f, data_02106464, name, name, data_02105ed0[0x78 / 4], AudioUtil_Rand() % n);
            AudioManager_QueueSpeech(gAudioManager, buf);
        } else {
            u8 n;
            BOOL ok;
            const char *name;
            n = o->fb9c;
            if (n == 0)
                return;
            ok = TRUE;
            if (o->fb94 != 0 && o->fb94 < 360)
                ok = FALSE;
            else
                o->fb94 = 1;
            if (!ok)
                return;
            name = data_02106144[o->f83c].name;
            AudioUtil_SNPrintf(buf2, 0x3f, data_02106464, name, name, data_02105f50[1], AudioUtil_Rand() % n);
            AudioManager_QueueSpeech(gAudioManager, buf2);
        }
    }
}

#pragma thumb reset
