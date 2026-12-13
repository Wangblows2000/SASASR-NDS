#include <nitro/types.h>

typedef struct { u32 v; } H_02050a4c;
typedef struct { H_02050a4c h; s32 type; } V_02050a4c;

typedef struct UnkArg_02050a4c {
    u8 pad0[8];
    u8 *type;   /* 0x08 */
    u32 *val;   /* 0x0c */
} UnkArg_02050a4c;

extern u8 data_0210afe0[];
void func_0206c1e8(H_02050a4c h, s32 type);
s32 func_0206cf08(void *self, V_02050a4c *v);
void func_0206cf6c(void *self, V_02050a4c *v, s32 i);
void func_0206c784(V_02050a4c *v);

#pragma thumb on

static inline void Get(UnkArg_02050a4c *a, u32 *t) { *t = *a->type; }
static inline void MakeVar(V_02050a4c *v, UnkArg_02050a4c *a) {
    s32 type; Get(a, (u32 *)&type);
    v->h.v = *a->val;
    v->type = type;
    func_0206c1e8(v->h, type);
}

void func_02050a4c(s32 p0, UnkArg_02050a4c *p1) {
    V_02050a4c t;
    V_02050a4c u;
    s32 i;
    s32 n;
    MakeVar(&t, p1);
    n = func_0206cf08(data_0210afe0, &t);
    func_0206c784(&t);
    if (n > 0) {
        for (i = n - 1; i >= 0; i--) {
            MakeVar(&u, p1);
            func_0206cf6c(data_0210afe0, &u, i);
            func_0206c784(&u);
        }
    }
}

#pragma thumb reset
