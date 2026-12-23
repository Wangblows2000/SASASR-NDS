#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char *s;
    s32 refs;
} UnkEntry_020b37ec;

void *SBRefStrHash(void *a);
UnkEntry_020b37ec *TableLookup(void *h, UnkEntry_020b37ec *k);
void TableEnter(void *h, UnkEntry_020b37ec *k);
char *goastrdup(const char *s);

char *SBRefStr(void *a, char *s) {
    UnkEntry_020b37ec k;
    UnkEntry_020b37ec *e;
    k.s = s;
    e = TableLookup(SBRefStrHash(a), &k);
    if (e != 0) {
        e->refs++;
        return e->s;
    }
    k.s = goastrdup(s);
    k.refs = 1;
    TableEnter(SBRefStrHash(a), &k);
    return k.s;
}

#pragma thumb reset
