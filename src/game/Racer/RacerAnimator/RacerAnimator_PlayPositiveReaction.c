#include <nitro/types.h>
#include <w13/rand.h>
#pragma thumb on
typedef struct { u8 pad[0x10]; void *f10; } UnkQ_0202f0ac;
typedef struct {
    u8 pad[0x40];
    UnkQ_0202f0ac *f40;
    u8 pad44[0xc4c - 0x44];
    UnkQ_0202f0ac *fc4c;
    u8 bc50;
} UnkP_0202f0ac;
typedef struct {
    u8 pad[0x24];
    u8 pad24[0x3c-0x24];
    void *f3c;
    u8 pad40[4];
    void *f44;
    u8 pad48[4];
    void *f4c;
    u8 pad50[0x100 - 0x50];
    UnkP_0202f0ac *f100;
    s32 f104;
    s32 f108;
    u8 pad10c[4];
    s32 f110;
    s32 f114;
    u8 pad118[3];
    u8 b11b;
} UnkObj_0202f0ac;
extern UnkRand_w13 gRandom;
void AnimPlayer_Play(void *, void *, s32, s32, s32, s32);

static inline void Play_0202f0ac(UnkObj_0202f0ac *o, void *h) {
    UnkP_0202f0ac *p = o->f100;
    UnkQ_0202f0ac *q = p->bc50 ? p->fc4c : p->f40;
    AnimPlayer_Play(q->f10, h, 0, 0x1000, o->f104 == 0 ? 2 : 8, 0);
}

void RacerAnimator_PlayPositiveReaction(UnkObj_0202f0ac *o) {
    if (o->b11b != 0 || o->f114 != 0) return;
    switch (Rand32_w13(&gRandom, 3)) {
    case 0:
        if (o->f110 != 0 && o->f3c != 0 && o->f104 <= 1) {
            Play_0202f0ac(o, o->f3c);
            o->f104 = 1;
            o->f108 = 7;
            return;
        }
        break;
    case 1:
        if (o->f110 != 0 && o->f44 != 0 && o->f104 <= 1) {
            Play_0202f0ac(o, o->f44);
            o->f104 = 1;
            o->f108 = 8;
            return;
        }
        break;
    case 2:
        if (o->f110 != 0 && o->f4c != 0 && o->f104 <= 1) {
            Play_0202f0ac(o, o->f4c);
            o->f104 = 1;
            o->f108 = 9;
            return;
        }
        break;
    }
}
#pragma thumb reset
