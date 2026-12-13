#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 a; u32 b; } UnkVar_0204d254;
typedef struct { u32 arr[4]; s32 n; } UnkSub_0204d254;
typedef struct { u8 pad[0xacc]; UnkSub_0204d254 sub; } UnkG_0204d254;
typedef struct { u32 f0; } UnkArgs_0204d254;
typedef struct { u8 pad[8]; u8 *f8; UnkArgs_0204d254 *fc; } UnkMsg_0204d254;
extern UnkG_0204d254 *data_027e0064;
extern u8 data_0210afe0[];
void func_0206c1e8(u32, u32);
void *func_0206cf10(void *, UnkVar_0204d254 *, s32);
u32 func_0206a0a0(void *);
void func_0206c784(UnkVar_0204d254 *);
static inline void VarInit_0204d254(UnkVar_0204d254 *t, u32 a, u8 b) {
    t->a = a;
    t->b = b;
    func_0206c1e8(a, b);
}
void func_0204d254(void *o, UnkMsg_0204d254 *m) {
    s32 i;
    UnkSub_0204d254 *s;
    u32 x;
    UnkVar_0204d254 t;
    s32 y;
    s = &data_027e0064->sub;
    for (i = 0; i < s->n; i++) {
        VarInit_0204d254(&t, m->fc->f0, *m->f8);
        x = func_0206a0a0(func_0206cf10(data_0210afe0, &t, *(s32 *)&y = i));
        func_0206c784(&t);
        s->arr[i] = x;
    }
}
#pragma thumb reset
