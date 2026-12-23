#ifndef LIBS_GAMESPY_GSTATS_GBUCKET_H
#define LIBS_GAMESPY_GSTATS_GBUCKET_H

#include <nitro/types.h>
#include "base.h"

typedef struct W36Var W36Var;
typedef struct W36VarMgr W36VarMgr;
typedef struct bucket bucket;

struct bucket {
    /* 000 */ char *name;  /* own copy, key of the hash table */
    /* 004 */ s32 type;  /* bucket_t */
    /* 008 */ s32 nsamples;  /* number of samples for BucketAvg; 1 after BucketNew, 0 after BucketSet */
    /* 00c */ union { s32 ival; double fval; char *sval; } vals;
};

struct W36VarMgr {
    void *tab;
};

struct W36Var {
    const char *name;
    s32 type;
    s32 f8;
    union {
        s32 i;
        double d;
        char *s;
    } v;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 g_buckets[];
extern u8 sIntResult_gbucket[];
extern u8 sDoubleResult_gbucket[];

void *BucketNew(W36VarMgr *m, const char *name, s32 type, const void *val);
s32 BucketSet(s32 p0, s32 p1, s32 p2);
void *BucketAdd(W36VarMgr *m, const char *name, const void *val);
void *BucketSub(W36VarMgr *m, const char *name, const void *val);
void *BucketMult(W36VarMgr *m, const char *name, const void *val);
void *BucketDiv(W36VarMgr *m, const char *name, const void *val);
s32 BucketConcat(s32 p0, s32 p1, s32 p2);
void *BucketAvg(W36VarMgr *m, const char *name, void *val);
s32 bint(s32 p0);
s32 bfloat(s32 p0, s32 p1);
char *BucketReplaceBackslashes(char *s);
void *DoSet(W36Var *v, const void *val);
s32 DoGet(u8 *p0);
bucket *DoFind(W36VarMgr *m, const char *name);
double _dadd(double a, double b);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GSTATS_GBUCKET_H */
