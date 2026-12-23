#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char key[0x100];
    u32 type;
} UnkSort_020b3584;

typedef struct {
    u32 f0;
    void *list;
    u8 pad8[0x490];
    UnkSort_020b3584 cur;
    UnkSort_020b3584 prev;
    s32 ascending;
} UnkCtx_020b3584;

typedef struct {
    u32 f0;
    UnkCtx_020b3584 *ctx;
} UnkGlobal_020b3584;

extern UnkGlobal_020b3584 SBOverrideMasterServer;
s32 IntKeyCompare(void **pa, void **pb);
s32 FloatKeyCompare(void **pa, void **pb);
s32 StrCaseKeyCompare(void **pa, void **pb);
s32 StrNoCaseKeyCompare(void **pa, void **pb);
s32 strlen(const char *s);
s32 strcmp(const char *a, const char *b);
void ArraySort(void *list, s32 (*cmp)(void **, void **));

void SBServerListSort(UnkCtx_020b3584 *c, s32 ascending, UnkSort_020b3584 s) {
    s32 (*cmp)(void **, void **);
    switch (s.type) {
    case 0:
        cmp = IntKeyCompare;
        break;
    case 1:
        cmp = FloatKeyCompare;
        break;
    case 2:
        cmp = StrCaseKeyCompare;
        break;
    case 3:
        cmp = StrNoCaseKeyCompare;
        break;
    default:
        cmp = StrNoCaseKeyCompare;
        break;
    }
    if (strlen(c->prev.key) == 0) {
        c->prev = s;
    } else if (strcmp(s.key, c->cur.key) != 0) {
        c->prev = c->cur;
    }
    c->cur = s;
    c->ascending = ascending;
    SBOverrideMasterServer.ctx = c;
    ArraySort(c->list, cmp);
}

#pragma thumb reset
