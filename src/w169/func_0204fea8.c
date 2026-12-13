#include <nitro/types.h>

typedef struct { u32 v; } H_0204fea8;
typedef struct { H_0204fea8 h; s32 type; } V_0204fea8;

typedef struct {
    u8 pad0[8];
    u8 *type;   /* 0x08 */
    u32 *val;   /* 0x0c */
} UnkArg_0204fea8;

typedef struct {
    u8 pad0[8];
    void *f8;
} UnkArr_0204fea8;

typedef struct {
    u16 name[0x2d];
    u16 f5a;
} UnkRec_0204fea8;

extern void *data_02118478;
extern u8 data_0210afe0[];

void func_0206c1e8(H_0204fea8 h, s32 type);
void func_0206c784(V_0204fea8 *v);
void func_0206c770(V_0204fea8 *dst, V_0204fea8 *src);
void func_0206cf08(void *self, V_0204fea8 *v);
V_0204fea8 *func_0206cf10(void *self, V_0204fea8 *v, s32 i);
void func_0206cf2c(void *self, V_0204fea8 *v, s32 i, V_0204fea8 *e);
u32 func_0204a4cc(void *, u32);
u32 func_0204a4e0(void *, u32);
UnkRec_0204fea8 *func_0204a4b8(void *, u32);
void *func_0204f394(UnkRec_0204fea8 *);
void func_020d5208(const void *src, void *dst, u32 size);

#pragma thumb on

static inline void Get(UnkArg_0204fea8 *a, u32 *t) { *t = a->type[1]; }
static inline void MakeVar(V_0204fea8 *v, UnkArg_0204fea8 *a) {
    s32 type; Get(a, (u32 *)&type);
    v->h.v = a->val[1];
    v->type = type;
    func_0206c1e8(v->h, type);
}

void func_0204fea8(void *unused, UnkArg_0204fea8 *req) {
    V_0204fea8 res;
    V_0204fea8 t0;
    V_0204fea8 t1;
    V_0204fea8 v_c;
    V_0204fea8 v_d;
    V_0204fea8 v_e;
    V_0204fea8 v_f;
    V_0204fea8 v_g;
    V_0204fea8 v_h;
    V_0204fea8 v_i;
    V_0204fea8 v_j;
    V_0204fea8 v_ec;
    V_0204fea8 v_ed;
    V_0204fea8 v_ee;
    V_0204fea8 v_ef;
    V_0204fea8 v_eg;
    V_0204fea8 v_eh;
    V_0204fea8 v_ei;
    V_0204fea8 v_ej;
    u32 id;
    u32 a;
    u32 b;
    UnkRec_0204fea8 *rec;
    UnkArr_0204fea8 *p;
    s32 n;
    u32 k;

    if (data_02118478 == 0) {
        return;
    }
    id = req->val[0];
    MakeVar(&t0, req);
    func_0206cf08(data_0210afe0, &t0);
    func_0206c784(&t0);
    MakeVar(&t1, req);
    func_0206c770(&res, func_0206cf10(data_0210afe0, &t1, 1));
    func_0206c784(&t1);
    p = (UnkArr_0204fea8 *)res.h.v;
    a = func_0204a4cc(data_02118478, id);
    b = func_0204a4e0(data_02118478, id);
    rec = func_0204a4b8(data_02118478, id);
    if (rec != 0) {
        func_020d5208(func_0204f394(rec), p->f8, 0xc);
        MakeVar(&v_c, req);
        v_d.h.v = a;
        v_d.type = 3;
        func_0206cf2c(data_0210afe0, &v_c, 0, &v_d);
        func_0206c784(&v_d);
        func_0206c784(&v_c);
        n = 0;
        MakeVar(&v_e, req);
        v_f.h.v = b;
        v_f.type = 2;
        func_0206cf2c(data_0210afe0, &v_e, 4, &v_f);
        func_0206c784(&v_f);
        func_0206c784(&v_e);
        for (k = 0; k < 4; k++) {
            if (rec[0].name[k * 11] != 0) {
                n++;
            }
        }
        MakeVar(&v_g, req);
        v_h.h.v = n;
        v_h.type = 3;
        func_0206cf2c(data_0210afe0, &v_g, 2, &v_h);
        func_0206c784(&v_h);
        func_0206c784(&v_g);
        MakeVar(&v_i, req);
        v_j.h.v = rec->f5a;
        v_j.type = 2;
        func_0206cf2c(data_0210afe0, &v_i, 3, &v_j);
        func_0206c784(&v_j);
        func_0206c784(&v_i);
    } else {
        MakeVar(&v_ec, req);
        v_ed.h.v = a;
        v_ed.type = 3;
        func_0206cf2c(data_0210afe0, &v_ec, 0, &v_ed);
        func_0206c784(&v_ed);
        func_0206c784(&v_ec);
        MakeVar(&v_ee, req);
        v_ef.h.v = b;
        v_ef.type = 2;
        func_0206cf2c(data_0210afe0, &v_ee, 4, &v_ef);
        func_0206c784(&v_ef);
        func_0206c784(&v_ee);
        MakeVar(&v_eg, req);
        v_eh.h.v = 0;
        v_eh.type = 2;
        func_0206cf2c(data_0210afe0, &v_eg, 2, &v_eh);
        func_0206c784(&v_eh);
        func_0206c784(&v_eg);
        MakeVar(&v_ei, req);
        v_ej.h.v = 0;
        v_ej.type = 2;
        func_0206cf2c(data_0210afe0, &v_ei, 3, &v_ej);
        func_0206c784(&v_ej);
        func_0206c784(&v_ei);
    }
    func_0206c784(&res);
}

#pragma thumb reset
