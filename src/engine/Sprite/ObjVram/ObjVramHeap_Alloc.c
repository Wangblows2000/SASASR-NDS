#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 next;
    u16 size;
} UnkBlk_0203f35c;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u32 f8;
    u32 fc;
    UnkBlk_0203f35c tab[1];
} UnkStruct_0203f35c;

u32 ObjVramHeap_Alloc(UnkStruct_0203f35c *p, u32 size) {
    u32 mask = p->f0 - 1;
    u32 blocks;
    u32 cur, prev, end;
    size = (size + mask) & ~mask;
    blocks = (u16)(size >> p->f2);
    end = p->f6;
    cur = p->f4;
    prev = cur;
    while (cur != end) {
        u32 s = p->tab[cur].size;
        if (s >= blocks) {
            if (blocks == s) {
                if (cur == prev) {
                    p->f4 = p->tab[cur].next;
                } else {
                    p->tab[prev].next = p->tab[cur].next;
                }
            } else {
                p->tab[cur + blocks].next = p->tab[cur].next;
                p->tab[cur + blocks].size = p->tab[cur].size - blocks;
                p->tab[cur].next = cur + blocks;
                p->tab[cur].size = blocks;
                if (cur == prev) {
                    p->f4 = p->f4 + blocks;
                } else {
                    p->tab[prev].next = cur + blocks;
                }
            }
            p->fc += size;
            return cur << p->f2;
        }
        prev = cur;
        cur = p->tab[cur].next;
    }
    return 0x1000000;
}

#pragma thumb reset
