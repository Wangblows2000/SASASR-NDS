#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 a;
    u32 b;
    u8 pad8[8];
    u32 v;
} UnkEnt_02041460;

typedef struct {
    u8 pad0[0x20];
    u32 f20;
    u32 f24;
    void *f28;
} UnkStruct_02041460;

typedef struct {
    u8 pad0[0x100];
    u32 f100[4];
} UnkMgr_02041460;

typedef struct {
    u32 w[3];
} UnkTmp_02041460;

extern void *data_027e018c;

s32 func_02042fb8(void *);
void func_020753a4(UnkTmp_02041460 *, u32, u32);
UnkMgr_02041460 *func_02043154(void *);

static inline void SetSlot(u32 i, u32 v) {
    UnkMgr_02041460 *m = func_02043154(data_027e018c);
    if (i < 4) {
        m->f100[i] = v;
    }
}

void func_02041460(UnkStruct_02041460 *p) {
    u32 mask;
    u32 i;
    if (p->f28 != NULL && func_02042fb8(data_027e018c) == 3) {
        mask = p->f20 & p->f24;
        if (mask != 0) {
            for (i = 0; i < 4; i++) {
                u32 bit = 1 << i;
                if (mask & bit) {
                    UnkTmp_02041460 tmp;
                    UnkEnt_02041460 *e = (UnkEnt_02041460 *)((u8 *)p + i * 8);
                    func_020753a4(&tmp, e->a, e->b);
                    SetSlot(i, e->v);
                    p->f24 &= ~bit;
                }
            }
        }
    }
}

#pragma thumb reset
