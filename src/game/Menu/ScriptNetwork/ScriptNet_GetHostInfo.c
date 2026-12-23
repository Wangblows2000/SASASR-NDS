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

extern void *gFrontEnd;
extern u8 gScriptArrayType[];

void ScriptValue_AddRef(H_0204fea8 h, s32 type);
void ScriptVariant_dtor(V_0204fea8 *v);
void ScriptVariant_ctorCopy(V_0204fea8 *dst, V_0204fea8 *src);
void ScriptArrayType_GetLength(void *self, V_0204fea8 *v);
V_0204fea8 *ScriptArrayType_GetAt(void *self, V_0204fea8 *v, s32 i);
void ScriptArrayType_SetAt(void *self, V_0204fea8 *v, s32 i, V_0204fea8 *e);
u32 FrontEnd_GetHostId(void *, u32);
u32 FrontEnd_IsHostEntryClosed(void *, u32);
UnkRec_0204fea8 *FrontEnd_GetHostGameInfo(void *, u32);
void *Text_NarrowUtf16(UnkRec_0204fea8 *);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

#pragma thumb on

static inline void Get(UnkArg_0204fea8 *a, u32 *t) { *t = a->type[1]; }
static inline void MakeVar(V_0204fea8 *v, UnkArg_0204fea8 *a) {
    s32 type; Get(a, (u32 *)&type);
    v->h.v = a->val[1];
    v->type = type;
    ScriptValue_AddRef(v->h, type);
}

void ScriptNet_GetHostInfo(void *unused, UnkArg_0204fea8 *req) {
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

    if (gFrontEnd == 0) {
        return;
    }
    id = req->val[0];
    MakeVar(&t0, req);
    ScriptArrayType_GetLength(gScriptArrayType, &t0);
    ScriptVariant_dtor(&t0);
    MakeVar(&t1, req);
    ScriptVariant_ctorCopy(&res, ScriptArrayType_GetAt(gScriptArrayType, &t1, 1));
    ScriptVariant_dtor(&t1);
    p = (UnkArr_0204fea8 *)res.h.v;
    a = FrontEnd_GetHostId(gFrontEnd, id);
    b = FrontEnd_IsHostEntryClosed(gFrontEnd, id);
    rec = FrontEnd_GetHostGameInfo(gFrontEnd, id);
    if (rec != 0) {
        MI_CpuCopy8(Text_NarrowUtf16(rec), p->f8, 0xc);
        MakeVar(&v_c, req);
        v_d.h.v = a;
        v_d.type = 3;
        ScriptArrayType_SetAt(gScriptArrayType, &v_c, 0, &v_d);
        ScriptVariant_dtor(&v_d);
        ScriptVariant_dtor(&v_c);
        n = 0;
        MakeVar(&v_e, req);
        v_f.h.v = b;
        v_f.type = 2;
        ScriptArrayType_SetAt(gScriptArrayType, &v_e, 4, &v_f);
        ScriptVariant_dtor(&v_f);
        ScriptVariant_dtor(&v_e);
        for (k = 0; k < 4; k++) {
            if (rec[0].name[k * 11] != 0) {
                n++;
            }
        }
        MakeVar(&v_g, req);
        v_h.h.v = n;
        v_h.type = 3;
        ScriptArrayType_SetAt(gScriptArrayType, &v_g, 2, &v_h);
        ScriptVariant_dtor(&v_h);
        ScriptVariant_dtor(&v_g);
        MakeVar(&v_i, req);
        v_j.h.v = rec->f5a;
        v_j.type = 2;
        ScriptArrayType_SetAt(gScriptArrayType, &v_i, 3, &v_j);
        ScriptVariant_dtor(&v_j);
        ScriptVariant_dtor(&v_i);
    } else {
        MakeVar(&v_ec, req);
        v_ed.h.v = a;
        v_ed.type = 3;
        ScriptArrayType_SetAt(gScriptArrayType, &v_ec, 0, &v_ed);
        ScriptVariant_dtor(&v_ed);
        ScriptVariant_dtor(&v_ec);
        MakeVar(&v_ee, req);
        v_ef.h.v = b;
        v_ef.type = 2;
        ScriptArrayType_SetAt(gScriptArrayType, &v_ee, 4, &v_ef);
        ScriptVariant_dtor(&v_ef);
        ScriptVariant_dtor(&v_ee);
        MakeVar(&v_eg, req);
        v_eh.h.v = 0;
        v_eh.type = 2;
        ScriptArrayType_SetAt(gScriptArrayType, &v_eg, 2, &v_eh);
        ScriptVariant_dtor(&v_eh);
        ScriptVariant_dtor(&v_eg);
        MakeVar(&v_ei, req);
        v_ej.h.v = 0;
        v_ej.type = 2;
        ScriptArrayType_SetAt(gScriptArrayType, &v_ei, 3, &v_ej);
        ScriptVariant_dtor(&v_ej);
        ScriptVariant_dtor(&v_ei);
    }
    ScriptVariant_dtor(&res);
}

#pragma thumb reset
