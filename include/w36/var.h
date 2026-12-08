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

extern W36VarMgr *data_02121040;

void *func_0209b238(void *tab, void *key);
void func_0209b1b0(void *tab, void *rec);
char *func_0209c140(const char *s);
void func_0209c69c(void *p);
W36Var *func_020ac240(W36VarMgr *m, const char *name);
void *func_020ac228(W36Var *v);
void *func_020ac1e0(W36Var *v, const void *val);
char *func_020ac1bc(char *s);
s32 *func_020ac198(s32 v);
double *func_020ac1a8(double v);
void *func_020ac0b8(W36VarMgr *m, const char *name, const void *val);

/* unnamed double soft-float helpers (draft with native double in scratch) */
double func_020e6b1c(double a, double b); /* _dadd */
double func_020e6e4c(double a, double b); /* _dsub */
double func_020e7200(double a, double b); /* _dmul */
double func_020e904c(double a, double b); /* _ddiv */
double func_020e7668(s32 a); /* _dflt */

#ifdef __cplusplus
}
#endif
#endif
