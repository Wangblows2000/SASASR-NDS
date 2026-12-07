#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1348];
    u32 key;
} UnkObj_02051020;

typedef struct {
    u32 f0;
    UnkObj_02051020 *f4;
} UnkG_02051020;

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02051020;

extern UnkG_02051020 data_021189c0;
extern char data_02108484[];
extern u32 func_020e378c(const char *s);
extern u32 func_02060de8(const char *s, u32 len, u32 poly);
s32 func_0204e8e8(UnkObj_02051020 *);
void func_0206c650(void *, s32);

#define KEY_02051020 func_02060de8(data_02108484, func_020e378c(data_02108484), 0x04c11db7)

static inline s32 Do_02051020(UnkG_02051020 *g)
{
    u32 k;
    s32 r;
    k = KEY_02051020;
    if (g->f4->key != k)
        return 1;
    r = func_0204e8e8(g->f4);
    k = KEY_02051020;
    if (g->f4->key != k)
        return 1;
    return r;
}

#pragma thumb on
void func_02051020(void *unused, UnkReq_02051020 *o)
{
    UnkG_02051020 *g = &data_021189c0;
    if (g->f4 == 0) {
        func_0206c650(o->f14, 1);
        return;
    }
    func_0206c650(o->f14, Do_02051020(g));
}
#pragma thumb reset
