#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1a];
    u16 seg : 5;
    u16 rest : 11;
    u8 pad1c[4];
} UnkNode_02033cbc;

typedef struct {
    s32 start;
    s32 count;
} UnkSeg_02033cbc;

typedef struct {
    s32 from;
    s32 to;
} UnkLink_02033cbc;

typedef struct {
    UnkNode_02033cbc *nodes;
    s32 f4;
    UnkSeg_02033cbc *segs;
    s32 fc;
    UnkLink_02033cbc *links;
    s32 nlinks;
} UnkPath_02033cbc;

typedef struct {
    u8 pad0[0x2658];
    UnkPath_02033cbc *path;
} UnkStruct_02033cbc;

#pragma thumb on
#pragma optimization_level 3
s32 Track_GetPrevPathNode(UnkStruct_02033cbc *o, int i)
{
    s32 k;
    s32 n;
    s32 start;
    s32 prev;
    s32 seg;
    UnkPath_02033cbc *p;

    p = o->path;
    seg = p->nodes[i].seg;
    prev = i - 1;
    start = p->segs[seg].start;
    if (prev < start) {
        n = p->nlinks;
        for (k = 0; k < n; k++) {
            if (i == p->links[k].to) {
                return p->links[k].from;
            }
        }
        return start + o->path->segs[seg].count - 1;
    }
    return prev;
}
#pragma thumb reset
