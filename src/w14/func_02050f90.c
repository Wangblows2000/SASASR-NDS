#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1348];
    u32 key;
} UnkObj_02050f90;

typedef struct {
    u32 f0;
    UnkObj_02050f90 *f4;
} UnkG_02050f90;

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02050f90;

extern UnkG_02050f90 data_021189c0;
extern char data_02108484[];
extern u32 func_020e378c(const char *s);
extern u32 func_02060de8(const char *s, u32 len, u32 poly);
s32 func_0204df6c(UnkObj_02050f90 *, u8);
void func_0206c650(void *, s32);

#define KEY_02050f90 func_02060de8(data_02108484, func_020e378c(data_02108484), 0x04c11db7)

static inline s32 Do_02050f90(UnkG_02050f90 *g, UnkReq_02050f90 *o)
{
    u32 k;
    s32 r;
    k = KEY_02050f90;
    if (g->f4->key != k)
        return 1;
    r = func_0204df6c(g->f4, (u8)o->fc[0]);
    k = KEY_02050f90;
    if (g->f4->key != k)
        return 1;
    return r;
}

#pragma thumb on
void func_02050f90(u8 *a, UnkReq_02050f90 *o)
{
    UnkG_02050f90 *g = &data_021189c0;
    s32 r;
    if (g->f4 == 0) {
        func_0206c650(o->f14, 1);
        return;
    }
    r = Do_02050f90(g, o);
    if (o->fc[1] != 0 && r == 0)
        *(s32 *)(a + 0x24) = 2;
    func_0206c650(o->f14, r);
}
#pragma thumb reset
