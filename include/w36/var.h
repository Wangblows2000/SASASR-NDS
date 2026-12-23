#ifndef W36_VAR_H
#define W36_VAR_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* script variable table: type 0 int, 1 double, 2 string */
typedef struct {
    const char *name;
    s32 type;
    s32 f8;
    union {
        s32 i;
        double d;
        char *s;
    } v;
} W36Var;

typedef struct {
    void *tab;
} W36VarMgr;

extern W36VarMgr *g_buckets;

void *TableLookup(void *tab, void *key);
void TableEnter(void *tab, void *rec);
char *goastrdup(const char *s);
void gsifree(void *p);
W36Var *DoFind(W36VarMgr *m, const char *name);
void *DoGet(W36Var *v);
void *DoSet(W36Var *v, const void *val);
char *BucketReplaceBackslashes(char *s);
s32 *bint(s32 v);
double *bfloat(double v);
void *BucketConcat(W36VarMgr *m, const char *name, const void *val);

/* unnamed double soft-float helpers (draft with native double in scratch) */
double _dflt(s32 a); /* _dflt */

#ifdef __cplusplus
}
#endif
#endif
