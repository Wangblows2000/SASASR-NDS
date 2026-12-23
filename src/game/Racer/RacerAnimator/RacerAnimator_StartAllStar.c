#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    void *f10;
} UnkRes_0202f8ec;

typedef struct {
    u8 pad0[0x40];
    UnkRes_0202f8ec *f40;
    u8 pad44[0xc4c - 0x44];
    UnkRes_0202f8ec *fc4c;
    u8 fc50;
} UnkOwner_0202f8ec;

typedef struct {
    u8 pad0[0xac - 0x0];
    void *fac;
    u8 padb0[0x100 - 0xb0];
    UnkOwner_0202f8ec *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
    u8 f118;
    u8 f119;
    u8 f11a;
    u8 f11b;
} UnkStruct_0202f8ec;

void AnimPlayer_Play(void *, void *, s32, s32, s32, s32);
BOOL Racer_IsCameraTarget(void *);
void CameraManager_ResetCurrent(void *);

typedef struct { u8 pad0[0x48]; void *f48; } UnkMgr_0202f8ec;
extern UnkMgr_0202f8ec *gRace;


#pragma thumb on
static inline UnkRes_0202f8ec *res_0202f8ec(UnkOwner_0202f8ec *w)
{
    if (w->fc50 != 0) {
        return w->fc4c;
    }
    return w->f40;
}

static inline BOOL start_0202f8ec(UnkStruct_0202f8ec *o)
{
    if (o->f110 != 0 && o->fac != NULL && o->f104 <= 7) {
        AnimPlayer_Play(res_0202f8ec(o->f100)->f10, o->fac, 2, 0x1000, o->f104 == 0 ? 2 : 8, 0);
        o->f104 = 7;
        o->f108 = 0x15;
        return TRUE;
    }
    return FALSE;
}

void RacerAnimator_StartAllStar(UnkStruct_0202f8ec *o)
{
    if (o->f114 == 0) {
        if (Racer_IsCameraTarget(o->f100)) {
            CameraManager_ResetCurrent(gRace->f48);
        }
        o->f114 = 1;
        start_0202f8ec(o);
    }
}
#pragma thumb reset
