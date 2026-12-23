#include <nitro/types.h>
#include "w13/rand.h"

typedef struct { fx32 x, y, z; } Vec_02019350;

typedef struct {
    u8 pad0[0x114];
    s32 f114;
} Ctl_02019350;

typedef struct {
    u8 pad0[4];
    Vec_02019350 pos;
    u8 pad10[0x764 - 0x10];
    Ctl_02019350 *f764;
    u8 pad768[0x834 - 0x768];
    s32 f834;
    u8 pad838[0x928 - 0x838];
    s32 f928;
    u8 pad92c[0x938 - 0x92c];
    s32 f938;
    u8 pad93c[0x958 - 0x93c];
    s32 f958;
    u8 pad95c[0xb58 - 0x95c];
    s32 fb58;
} Racer_02019350;

typedef struct {
    u8 pad0[4];
    Vec_02019350 pos;
} Src_02019350;

typedef struct {
    u8 pad0[0x174];
    u8 f174[0xb18 - 0x174];
    s32 fb18;
    u8 padb1c[0xb94 - 0xb1c];
    s32 fb94;
    u8 padb98[0xbcd - 0xb98];
    u8 fbcd;
} G_02019350;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
} Mgr_02019350;

extern G_02019350 *gGameData;
extern Mgr_02019350 *gRace;
extern Racer_02019350 *gRacers[];
extern s32 gDebugForcedPickup;
extern UnkRand_w13 data_0211514c;
extern u8 sPickupFrequency[18][6];
extern void *gAudioManager;
void AudioManager_PlayEffect3D(void *, u32, Vec_02019350 *);
void Racer_SetPickup(Racer_02019350 *, s32, s32);
void Racer_ShowPickupEffect(Racer_02019350 *, Vec_02019350 *);
void SaveData_IncrementU32(void *, void *);

#pragma thumb on
static inline BOOL IsIdle_02019350(Ctl_02019350 *c)
{
    BOOL ret = TRUE;
    if (c->f114 != 0 && c->f114 != 3) {
        ret = FALSE;
    }
    return ret;
}

void Pickup_Collect(Src_02019350 *src, Racer_02019350 *r)
{
    Vec_02019350 rp;
    Vec_02019350 sp;
    s32 force = 0;
    G_02019350 *g = gGameData;
    s32 res;

    if (g->fb18 == 1 && g->fbcd == 0 && r->f928 == 10000 && gDebugForcedPickup != 0x12) {
        BOOL found = FALSE;
        s32 i;
        s32 n = gRace->f774;
        for (i = 0; i < n; i++) {
            Racer_02019350 *p = gRacers[i];
            if (p->f938 == 0x12 || p->f958 > 0 || !IsIdle_02019350(p->f764)) {
                found = TRUE;
                break;
            }
        }
        if (!found) {
            force = 1;
        }
    }
    res = g->fb94;
    if (res == 0) {
        if (force) {
            res = 0x12;
        } else {
            s32 col = r->fb58 - 1;
            s32 v;
            s32 acc;
            s32 i;
            if (col < 0) {
                col = 0;
            }
            {
                u32 max;
                data_0211514c.x = data_0211514c.mul * data_0211514c.x + data_0211514c.add;
                max = sPickupFrequency[0][col];
                if (max == 0) {
                    v = data_0211514c.x >> 32;
                } else {
                    v = ((data_0211514c.x >> 32) * max) >> 32;
                }
            }
            acc = 0;
            for (i = 1; i < 18; i++) {
                res = i;
                acc += sPickupFrequency[i][col];
                if (acc > v) {
                    break;
                }
            }
        }
    }
    if (r->f834 == 0 && gDebugForcedPickup != 0) {
        res = gDebugForcedPickup;
    }
    rp.x = r->pos.x;
    rp.y = r->pos.y;
    rp.z = r->pos.z;
    AudioManager_PlayEffect3D(gAudioManager, 0x675abf8e, &rp);
    Racer_SetPickup(r, res, 0);
    sp.x = src->pos.x;
    sp.y = src->pos.y;
    sp.z = src->pos.z;
    Racer_ShowPickupEffect(r, &sp);
    if (r->f834 == 0) {
        SaveData_IncrementU32(gGameData->f174, (u8 *)((u32)gGameData->f174 + 0xe0));
    }
}
#pragma thumb reset
