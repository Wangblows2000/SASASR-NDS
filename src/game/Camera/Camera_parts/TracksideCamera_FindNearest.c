#include <nitro/types.h>
#include "base.h"

typedef struct TrackCameraPoint TrackCameraPoint;
typedef struct UnkGame_02012be8 UnkGame_02012be8;
typedef struct UnkNode_02012be8 UnkNode_02012be8;
typedef struct UnkObj_02012be8 UnkObj_02012be8;
typedef struct UnkPath_02012be8 UnkPath_02012be8;
typedef struct VecFx32 VecFx32;

typedef s32 fx32;

struct VecFx32 {
    /* 000 */ fx32 x;
    /* 004 */ fx32 y;
    /* 008 */ fx32 z;
};

struct TrackCameraPoint {
    /* 000 */ VecFx32 position;
    /* 00c */ s32 pathNode;  /* nearest node */
    /* 010 */ u8 isTourCamera;  /* used by the intro tour; the others follow the racer */
};

struct UnkNode_02012be8 {
    u8 pad0[0x1a];
    u16 key : 5;
    u16 rest : 11;
    u8 pad1c[4];
};

struct UnkPath_02012be8 {
    UnkNode_02012be8 *nodes;
};

struct UnkObj_02012be8 {
    u8 pad0[0x2658];
    UnkPath_02012be8 *path;
};

struct UnkGame_02012be8 {
    u8 pad0[0x26c];
    s32 count;
    s32 f270;
    u8 pad274[0xc];
    TrackCameraPoint slots[1];
};

extern UnkGame_02012be8 *gRace;
extern UnkObj_02012be8 *gTrack;

/* The local gives the loop limit its own spill slot, above the path pointer. */
static inline s32 Count_02012be8(UnkGame_02012be8 *g)
{
    s32 n = g->count;
    return n;
}

/* The path pointer is read again on every pass; only its address is hoisted. */
static inline u32 Key_02012be8(UnkObj_02012be8 *o, s32 i)
{
    UnkPath_02012be8 *volatile *path = (UnkPath_02012be8 *volatile *)&o->path;
    return (*path)->nodes[i].key;
}

#pragma thumb on
s32 TracksideCamera_FindNearest(void *unused, s32 idx, u8 flag)
{
    UnkGame_02012be8 *g = gRace;
    s32 min;
    s32 i;
    s32 best;
    u32 key;

    if (g->f270 == 0) {
        flag = 0;
    }
    best = -1;
    key = gTrack->path->nodes[idx].key;
    min = 1000000;
    for (i = 0; i < Count_02012be8(g); i++) {
        s32 v = g->slots[i].position.x;
        if (v >= 0 && flag == (*(u8 *)&g->slots[i].position.y)) {
            if (key == Key_02012be8(gTrack, v) || flag != 0) {
                s32 d = v - idx;
                if (d < 0) {
                    d = -d;
                }
                if (d < min) {
                    best = i;
                    min = d;
                }
            }
        }
    }
    return best;
}
#pragma thumb reset
