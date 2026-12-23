#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1a];
    u16 key : 5;
    u16 rest : 11;
    u8 pad1c[4];
} UnkNode_02012be8;

typedef struct {
    UnkNode_02012be8 *nodes;
} UnkPath_02012be8;

typedef struct {
    u8 pad0[0x2658];
    UnkPath_02012be8 *path;
} UnkObj_02012be8;

typedef struct {
    s32 node;
    u8 flag;
    u8 pad5[0xf];
} UnkSlot_02012be8;

typedef struct {
    u8 pad0[0x26c];
    s32 count;
    s32 f270;
    u8 pad274[0xc];
    UnkSlot_02012be8 slots[1];
} UnkGame_02012be8;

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
        s32 v = g->slots[i].node;
        if (v >= 0 && flag == g->slots[i].flag) {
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
