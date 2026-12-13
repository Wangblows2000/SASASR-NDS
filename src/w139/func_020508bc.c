#include <nitro/types.h>

typedef struct { u32 v; } H_020508bc;
typedef struct { H_020508bc h; s32 type; } V_020508bc;

typedef struct UnkArg_020508bc {
    u8 pad0[8];
    u8 *type;   /* 0x08 */
    u32 *val;   /* 0x0c */
    s32 count;  /* 0x10 */
} UnkArg_020508bc;

typedef struct {
    u8 pad0[9];
    u8 a : 2;
    u8 b : 1;
} UnkPlayer_020508bc;

extern void *data_027e018c;
extern void *data_02118478;
extern u8 data_0210afe0[];
void *func_02043154(void *);
u32 func_02041f94(void *);
UnkPlayer_020508bc *func_0204ac08(void *, u32, s32);
void func_0206c1e8(H_020508bc h, s32 type);
void func_0206cf2c(void *self, V_020508bc *v, s32 i, V_020508bc *e);
void func_0206c784(V_020508bc *v);

#pragma thumb on

static inline void Get(UnkArg_020508bc *a, u32 *t) { *t = *a->type; }
static inline void MakeVar(V_020508bc *v, UnkArg_020508bc *a) {
    s32 type; Get(a, (u32 *)&type);
    v->h.v = *a->val;
    v->type = type;
    func_0206c1e8(v->h, type);
}

void func_020508bc(s32 p0, UnkArg_020508bc *p1) {
    V_020508bc a;
    V_020508bc b;
    V_020508bc c;
    V_020508bc d;
    u32 id;
    UnkPlayer_020508bc *pl;
    if (p1->count > 1) {
        id = p1->val[1];
    } else {
        id = func_02041f94(func_02043154(data_027e018c));
    }
    pl = func_0204ac08(data_02118478, id, 1);
    if (pl != NULL) {
        MakeVar(&a, p1);
        b.h.v = pl->b;
        b.type = 2;
        func_0206cf2c(data_0210afe0, &a, 0, &b);
        func_0206c784(&b);
        func_0206c784(&a);
        MakeVar(&c, p1);
        d.h.v = pl->a;
        d.type = 2;
        func_0206cf2c(data_0210afe0, &c, 1, &d);
        func_0206c784(&d);
        func_0206c784(&c);
    }
}

#pragma thumb reset
