#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1a];
    u16 seg : 5;
    u16 type : 4;
    u16 rest : 7;
    u8 pad1c[4];
} UnkNode_02019790;

typedef struct {
    s32 from;
    s32 to;
} UnkLink_02019790;

typedef struct {
    UnkNode_02019790 *nodes;
    u8 pad4[0xc];
    UnkLink_02019790 *links;
    s32 nlinks;
} UnkPath_02019790;

typedef struct {
    u8 pad0[0x2658];
    UnkPath_02019790 *path;
} UnkTrack_02019790;

typedef struct {
    u8 pad0[0x80];
    u32 mask;
} UnkStruct_02019790;

extern UnkTrack_02019790 *gTrack;

s32 Track_GetNextPathNode(UnkTrack_02019790 *g, s32 i);

#pragma thumb on

static inline s32 FollowLink_02019790(UnkStruct_02019790 *p, UnkTrack_02019790 *g, s32 id)
{
    s32 j;
    if (g->path->nodes[id].type & 8) {
        for (j = 0; j < g->path->nlinks; j++) {
            if (id == g->path->links[j].from && (p->mask & (1 << j))) {
                return g->path->links[j].to;
            }
        }
    }
    return id;
}

s32 AiController_AdvancePathNode(UnkStruct_02019790 *p, s32 id, s32 n)
{
    s32 i;
    UnkTrack_02019790 *g = gTrack;
    for (i = 0; i < n; i++) {
        s32 prev = id;
        id = FollowLink_02019790(p, g, id);
        if (prev == id) {
            id = Track_GetNextPathNode(g, id);
        }
    }
    return id;
}

#pragma thumb reset
