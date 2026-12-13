#include <nitro/types.h>

typedef struct { u32 v; } H_02050818;
typedef struct { H_02050818 h; s32 type; } V_02050818;

typedef struct UnkArg_02050818 {
    u8 pad0[8];
    u8 *type;   /* 0x08 */
    u32 *val;   /* 0x0c */
    s32 count;  /* 0x10 */
} UnkArg_02050818;

typedef struct {
    u8 pad0[9];
    u8 a : 2;
    u8 b : 1;
} UnkPlayer_02050818;

extern void *data_027e018c;
extern void *data_02118478;
extern u8 data_0210afe0[];
void *func_02043154(void *);
u32 func_02041f94(void *);
UnkPlayer_02050818 *func_0204ac08(void *, u32, s32);
void func_0206c1e8(H_02050818 h, s32 type);
V_02050818 *func_0206cf10(void *self, V_02050818 *v, s32 i);
s32 func_0206a0a0(V_02050818 *v);
void func_0206c784(V_02050818 *v);

#pragma thumb on

static inline void Get(UnkArg_02050818 *a, u32 *t) { *t = *a->type; }
static inline void MakeVar(V_02050818 *v, UnkArg_02050818 *a) {
    s32 type; Get(a, (u32 *)&type);
    v->h.v = *a->val;
    v->type = type;
    func_0206c1e8(v->h, type);
}

void func_02050818(s32 p0, UnkArg_02050818 *p1) {
    V_02050818 a;
    V_02050818 c;
    UnkPlayer_02050818 *pl;
    pl = func_0204ac08(data_02118478, func_02041f94(func_02043154(data_027e018c)), 1);
    if (pl != NULL) {
        MakeVar(&a, p1);
        pl->b = (u8)func_0206a0a0(func_0206cf10(data_0210afe0, &a, 0));
        func_0206c784(&a);
        MakeVar(&c, p1);
        pl->a = (u8)func_0206a0a0(func_0206cf10(data_0210afe0, &c, 1));
        func_0206c784(&c);
    }
}

#pragma thumb reset
