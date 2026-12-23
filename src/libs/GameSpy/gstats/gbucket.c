#include <nitro/types.h>
#include "libs/GameSpy/gstats/gbucket.h"
#include "libs/GameSpy/common/hashtable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/string.h"
#include "libs/Runtime/fp/d_div.h"
#include "libs/Runtime/fp/d_itod.h"
#include "libs/Runtime/fp/d_mul.h"

/* script variable table: type 0 int, 1 double, 2 string */

/* unnamed double soft-float helpers (draft with native double in scratch) */

#pragma thumb on

void *BucketNew(W36VarMgr *m, const char *name, s32 type, const void *val) {
    W36Var v;
    if (m == 0) {
        m = (*(W36VarMgr * *)g_buckets);
    }
    v.name = (const char *)goastrdup((s32)name);
    v.type = type;
    v.v.i = 0;
    v.f8 = 1;
    DoSet(&v, val);
    TableEnter(m->tab, &v);
    return (void *)DoGet((u8 *)DoFind(m, name));
}

s32 BucketSet(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)())DoFind)();
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)t0 + 0x8) = 0;
    s32 t1 = (s32)DoSet((W36Var *)t0, (const void *)p2);
    return t1;
}

#pragma thumb reset

/* script variable table: type 0 int, 1 double, 2 string */

/* unnamed double soft-float helpers (draft with native double in scratch) */

#pragma thumb on

void *BucketAdd(W36VarMgr *m, const char *name, const void *val) {
    bucket *v = DoFind(m, name);
    if (v == 0) {
        return 0;
    }
    if (v->type == 0) {
        return DoSet((W36Var *)v, (const void *)bint(*(const s32 *)val + *(s32 *)DoGet((u8 *)v)));
    }
    if (v->type == 1) {
        return DoSet((W36Var *)v, ((double * (*)(double))bfloat)(*(const double *)val + *(double *)DoGet((u8 *)v)));
    }
    return (void *)BucketConcat((s32)m, (s32)name, (s32)val);
}

#pragma thumb reset

/* script variable table: type 0 int, 1 double, 2 string */

/* unnamed double soft-float helpers (draft with native double in scratch) */

#pragma thumb on

void *BucketSub(W36VarMgr *m, const char *name, const void *val) {
    bucket *v = DoFind(m, name);
    if (v == 0) {
        return 0;
    }
    if (v->type == 0) {
        return DoSet((W36Var *)v, (const void *)bint(*(s32 *)DoGet((u8 *)v) - *(const s32 *)val));
    }
    if (v->type == 1) {
        return DoSet((W36Var *)v, ((double * (*)(double))bfloat)(*(double *)DoGet((u8 *)v) - *(const double *)val));
    }
    return (void *)DoGet((u8 *)v);
}

#pragma thumb reset

/* script variable table: type 0 int, 1 double, 2 string */

/* unnamed double soft-float helpers (draft with native double in scratch) */

#pragma thumb on

void *BucketMult(W36VarMgr *m, const char *name, const void *val) {
    bucket *v = DoFind(m, name);
    if (v == 0) {
        return 0;
    }
    if (v->type == 0) {
        return DoSet((W36Var *)v, (const void *)bint(*(s32 *)DoGet((u8 *)v) * *(const s32 *)val));
    }
    if (v->type == 1) {
        return DoSet((W36Var *)v, ((double * (*)(double))bfloat)(*(const double *)val * *(double *)DoGet((u8 *)v)));
    }
    return (void *)DoGet((u8 *)v);
}

#pragma thumb reset

/* script variable table: type 0 int, 1 double, 2 string */

/* unnamed double soft-float helpers (draft with native double in scratch) */

#pragma thumb on

void *BucketDiv(W36VarMgr *m, const char *name, const void *val) {
    bucket *v = DoFind(m, name);
    if (v == 0) {
        return 0;
    }
    if (v->type == 0) {
        return DoSet((W36Var *)v, (const void *)bint(*(s32 *)DoGet((u8 *)v) / *(const s32 *)val));
    }
    if (v->type == 1) {
        return DoSet((W36Var *)v, ((double * (*)(double))bfloat)(*(double *)DoGet((u8 *)v) / *(const double *)val));
    }
    return (void *)DoGet((u8 *)v);
}

s32 BucketConcat(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)())DoFind)();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = DoGet((u8 *)t0);
    s32 t2 = ((s32 (*)())strlen)();
    s32 t3 = ((s32 (*)())strlen)(p2);
    s32 t4 = ((s32 (*)())gsimalloc)(((t2 + t3) + 0x1));
    strcpy((char *)t4, (const char *)t1);
    strcat((char *)t4, (const char *)p2);
    DoSet((W36Var *)t0, (const void *)t4);
    gsifree(t4);
    s32 t5 = DoGet((u8 *)t0);
    return t5;
}

#pragma thumb reset

/* script variable table: type 0 int, 1 double, 2 string */

/* unnamed double soft-float helpers (draft with native double in scratch) */

#pragma thumb on

void *BucketAvg(W36VarMgr *m, const char *name, void *val) {
    bucket *v = DoFind(m, name);
    if (v == 0) {
        return 0;
    }
    if (v->type == 0) {
        s32 *cur = (s32 *)DoGet((u8 *)v);
        s32 n = ++v->nsamples;
        return DoSet((W36Var *)v, (const void *)bint((*(s32 *)val + n * *cur) / n));
    }
    if (v->type == 1) {
        double *cur = (double *)DoGet((u8 *)v);
        s32 n = ++v->nsamples;
        double sum = _dadd(*(const double *)val, ((double (*)(double, double))_dmul)(((double (*)(s32))_dflt)(n), *cur));
        return DoSet((W36Var *)v, ((double * (*)(double))bfloat)(((double (*)(double, double))_ddiv)(sum, ((double (*)(s32))_dflt)(n))));
    }
    return (void *)DoGet((u8 *)v);
}

s32 bint(s32 p0) {
    *(u32 *)((u8 *)g_buckets + 0x4) = p0;
    return (s32)sIntResult_gbucket;
}

s32 bfloat(s32 p0, s32 p1) {
    *(u32 *)((u8 *)g_buckets + 0x8) = p0;
    *(u32 *)((u8 *)g_buckets + 0xc) = p1;
    return (s32)sDoubleResult_gbucket;
}

char *BucketReplaceBackslashes(char *s) {
    char *ret = s;
    char c;
    while ((c = *s) != 0) {
        if (c == '\\') {
            *s = '/';
        }
        s++;
    }
    return ret;
}

#pragma thumb reset

/* script variable table: type 0 int, 1 double, 2 string */

/* unnamed double soft-float helpers (draft with native double in scratch) */

#pragma thumb on

void *DoSet(W36Var *v, const void *val) {
    if (v->type == 0) {
        v->v.i = *(const s32 *)val;
    } else if (v->type == 1) {
        v->v.d = *(const double *)val;
    } else if (v->type == 2) {
        if (v->v.s != 0) {
            gsifree((s32)v->v.s);
        }
        if (val == 0) {
            v->v.s = 0;
        } else {
            v->v.s = BucketReplaceBackslashes((char *)goastrdup((s32)val));
        }
    }
    return (void *)DoGet((u8 *)v);
}

s32 DoGet(u8 *p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    if (*(u32 *)((u8 *)p0 + 0x4) == 2) {
        return *(u32 *)((u8 *)p0 + 0xc);
    }
    return (s32)((u8 *)p0 + 0xc);
}

#pragma thumb reset

/* script variable table: type 0 int, 1 double, 2 string */

/* unnamed double soft-float helpers (draft with native double in scratch) */

#pragma thumb on

bucket *DoFind(W36VarMgr *m, const char *name) {
    bucket k;
    if (m == 0) {
        m = (*(W36VarMgr * *)g_buckets);
    }
    k.name = (char *)name;
    return (bucket *)TableLookup(m->tab, (s32)&k);
}

#pragma thumb reset

