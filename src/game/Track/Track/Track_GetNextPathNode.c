#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1a];
    u16 seg : 5;
    u16 rest : 11;
    u8 pad1c[4];
} UnkNode_02033c6c;

typedef struct {
    s32 start;
    s32 count;
} UnkSeg_02033c6c;

typedef struct {
    s32 from;
    s32 to;
} UnkLink_02033c6c;

typedef struct {
    UnkNode_02033c6c *nodes;
    s32 f4;
    UnkSeg_02033c6c *segs;
    s32 fc;
    UnkLink_02033c6c *links;
    s32 nlinks;
} UnkPath_02033c6c;

typedef struct {
    u8 pad0[0x2658];
    UnkPath_02033c6c *path;
} UnkStruct_02033c6c;

#pragma thumb on
s32 Track_GetNextPathNode(UnkStruct_02033c6c *o, s32 i)
{
    UnkPath_02033c6c *p = o->path;
    s32 seg = p->nodes[i].seg;
    s32 next = i + 1;
    s32 start = p->segs[seg].start;
    s32 k;
    s32 n;
    if (next >= start + p->segs[seg].count) {
        n = p->nlinks;
        for (k = 0; k < n; k++) {
            if (i == p->links[k].from) {
                return p->links[k].to;
            }
        }
        return start;
    }
    return next;
}
#pragma thumb reset
