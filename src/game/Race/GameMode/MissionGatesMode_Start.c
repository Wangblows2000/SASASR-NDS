#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkHash_02021ddc;

typedef struct {
    u8 pad0[0x1a];
    u16 f1a_lo : 13;
    u16 f1a : 3;
    u8 pad1c[4];
} UnkNode_02021ddc;

typedef struct {
    UnkNode_02021ddc *nodes;
} UnkList_02021ddc;

typedef struct {
    u8 pad0[0x50];
    s32 f50;
    u8 pad54[0x60 - 0x54];
    s32 f60;
} UnkEnt_02021ddc;

typedef struct {
    u8 pad0[0xc];
    s32 fc;
    u8 pad10[4];
    UnkEnt_02021ddc *f14[1];
} UnkObjHead_02021ddc;

extern u32 sMissionEndMarkerTypeHashGuard;
extern UnkHash_02021ddc sMissionEndMarkerTypeHash;
extern char data_021046f8[];
extern void *data_027e0060;
extern u8 *gGameData;
extern u8 *gTrack;
u32 NameHash_FromString(UnkHash_02021ddc *, const char *);
u8 *EntityManager_FindFirstByType(void *, u32);
s32 Track_GetPrevPathNode(u8 *, s32);
s32 MissionGatesMode_GetObjectiveForNode(u8 *, s32);

static inline UnkHash_02021ddc GetHash_02021ddc(void) {
    if (!(sMissionEndMarkerTypeHashGuard & 1)) {
        sMissionEndMarkerTypeHash.v = NameHash_FromString(&sMissionEndMarkerTypeHash, data_021046f8);
        sMissionEndMarkerTypeHashGuard |= 1;
    }
    return sMissionEndMarkerTypeHash;
}

static inline void Init_02021ddc(void) {
    u8 *r;
    UnkHash_02021ddc h = GetHash_02021ddc();
    r = EntityManager_FindFirstByType(data_027e0060, h.v);
    if (r != NULL) {
        *(u32 *)(gGameData + 0xbe4) = *(u32 *)(r + 0x68);
    }
}

#define NODES_02021ddc(g) ((*(UnkList_02021ddc **)((g) + 0x2658))->nodes)

void MissionGatesMode_Start(u8 *o) {
    s32 i;
    UnkEnt_02021ddc *ent;
    u8 *g;
    s32 n;
    u32 c;
    s32 m;

    Init_02021ddc();
    *(s32 *)(o + 0x218) = 0;
    for (i = 0; i < ((UnkObjHead_02021ddc *)o)->fc; i++) {
        ent = ((UnkObjHead_02021ddc *)o)->f14[i];
        n = ent->f50;
        g = gTrack;
        c = NODES_02021ddc(g)[n].f1a;
        while (n != 0) {
            m = Track_GetPrevPathNode(g, n);
            if (c != NODES_02021ddc(g)[m].f1a) {
                break;
            }
            n = m;
        }
        switch (MissionGatesMode_GetObjectiveForNode(o, n)) {
        case 1:
            if (ent->f60 == 2) {
                *(s32 *)(o + 0x218) += 1;
            }
            break;
        case 2:
            if (ent->f60 == 0) {
                *(s32 *)(o + 0x218) += 1;
            }
            break;
        case 3:
            if (ent->f60 == 1) {
                *(s32 *)(o + 0x218) += 1;
            }
            break;
        case 0:
        case 4:
            *(s32 *)(o + 0x218) += 1;
            break;
        }
    }
}

#pragma thumb reset
