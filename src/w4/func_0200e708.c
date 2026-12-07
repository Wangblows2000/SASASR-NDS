#include <nitro/types.h>

#pragma thumb on

#define MAX_0200e708(a, b) ((a) >= (b) ? (a) : (b))
#define ABS_0200e708(a) ((a) < 0 ? -(a) : (a))

typedef struct UnkStruct_0200e708_Racer {
    u32 unk0;
    fx32 x;
    fx32 y;
    fx32 z;
} UnkStruct_0200e708_Racer;

typedef struct UnkStruct_0200e708_Sub {
    u8 unk0[0x78];
    void *unk78;
} UnkStruct_0200e708_Sub;

typedef struct UnkStruct_0200e708 {
    u32 unk0;
    fx32 x;
    fx32 y;
    fx32 z;
    u8 unk10[0x30];
    UnkStruct_0200e708_Sub *unk40;
    u8 unk44[0xc];
    s32 timer;
    u8 unk54[4];
    u8 unk58;
} UnkStruct_0200e708;

typedef struct UnkStruct_0200e708_Glob {
    u8 unk0[0x774];
    s32 numRacers;
} UnkStruct_0200e708_Glob;

extern UnkStruct_0200e708_Glob *data_027e006c;
extern UnkStruct_0200e708_Racer *data_027e0074[];

void func_020395b0(UnkStruct_0200e708_Sub *p);
void func_020046e4(void *p, UnkStruct_0200e708_Sub *sub);
void func_02028b70(UnkStruct_0200e708_Racer *r, u32 *v);

static inline fx32 Abs_0200e708(fx32 v) {
    return v < 0 ? -v : v;
}

void func_0200e708(UnkStruct_0200e708 *s) {
    s32 i;
    UnkStruct_0200e708_Racer *r;
    fx32 dx;
    fx32 dy;
    fx32 dz;
    u32 v;
    if (s->timer != 0) {
        s->timer--;
    }
    if (s->unk58) {
        func_020395b0(s->unk40);
        func_020046e4(s->unk40->unk78, s->unk40);
    }
    if (s->timer == 0) {
        for (i = 0; i < data_027e006c->numRacers; i++) {
            r = data_027e0074[i];
            dx = Abs_0200e708(r->x - s->x);
            dy = Abs_0200e708(r->y - s->y);
            dz = Abs_0200e708(r->z - s->z);
            if (MAX_0200e708(dx, MAX_0200e708(dy, dz)) < 0x2d000) {
                v = 0x800;
                func_02028b70(r, &v);
                s->timer = 10;
            }
        }
    }
}

#pragma thumb reset
