#include <nitro/types.h>
#pragma thumb on
typedef struct {
    u8 pad[0x40];
    u32 n;
    u8 pad44[0x14];
    u32 flags[8];
    u32 vals[8];
} UnkSub_0204cf98;
typedef struct {
    u8 pad[0xacc];
    UnkSub_0204cf98 sub;
} UnkG_0204cf98;
typedef struct { u8 pad[0x14]; u8 f14[8]; } UnkMsg_0204cf98;
extern void *data_02114d7c;
extern UnkG_0204cf98 *data_027e0064;
u32 func_020207e0(void *);
u32 func_020207c8(void *, u32);
void func_0206c650(void *, s32);
void func_0204cf98(void *o, UnkMsg_0204cf98 *m) {
    u32 n;
    u32 i;
    n = func_020207e0(data_02114d7c);
    if (n == 0) {
        func_0206c650(m->f14, 0);
        return;
    }
    data_027e0064->sub.n = n;
    data_027e0064->sub.flags[0] = 0;
    { UnkSub_0204cf98 *s = &data_027e0064->sub; s->vals[0] = func_020207c8(data_02114d7c, 0); }
    for (i = 1; i < n; i++) {
        data_027e0064->sub.flags[i] = 1;
        { UnkSub_0204cf98 *s = &data_027e0064->sub; s->vals[i] = func_020207c8(data_02114d7c, i); }
    }
    func_0206c650(m->f14, 1);
}
#pragma thumb reset
