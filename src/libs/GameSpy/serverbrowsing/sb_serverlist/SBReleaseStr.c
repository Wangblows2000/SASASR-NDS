#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; u32 w; } Key_020b3830;
typedef struct { u32 a; s32 ref; } Ent_020b3830;

void *SBRefStrHash(void *p);
Ent_020b3830 *TableLookup(void *d, Key_020b3830 *k);
void TableRemove(void *d, Key_020b3830 *k);

void SBReleaseStr(void *p, u32 key) {
    Key_020b3830 k;
    Ent_020b3830 *e;
    k.v = key;
    e = TableLookup(SBRefStrHash(p), &k);
    if (e != 0) {
        if (--e->ref == 0) {
            TableRemove(SBRefStrHash(p), &k);
        }
    }
}

#pragma thumb reset
