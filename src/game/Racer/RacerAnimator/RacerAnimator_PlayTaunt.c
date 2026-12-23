#include <nitro/types.h>
#include <w13/rand.h>
#pragma thumb on
typedef struct { u8 pad[0x10]; void *f10; } UnkQ_0202f380;
typedef struct {
    u8 pad[0x40];
    UnkQ_0202f380 *f40;
    u8 pad44[0xc4c - 0x44];
    UnkQ_0202f380 *fc4c;
    u8 bc50;
} UnkP_0202f380;
typedef struct {
    u8 pad[0x54];
    void *f54;
    u8 pad58[4];
    void *f5c;
    u8 pad60[4];
    void *f64;
    u8 pad68[0xd4 - 0x68];
    void *fd4;
    u8 padd8[0x100 - 0xd8];
    UnkP_0202f380 *f100;
    s32 f104;
    s32 f108;
    u8 pad10c[4];
    s32 f110;
    s32 f114;
    u8 pad118[3];
    u8 b11b;
} UnkObj_0202f380;
extern UnkRand_w13 gRandom;
void AnimPlayer_Play(void *, void *, s32, s32, s32, s32);

static inline void Play_0202f380(UnkObj_0202f380 *o, void *h) {
    UnkP_0202f380 *p = o->f100;
    UnkQ_0202f380 *q = p->bc50 ? p->fc4c : p->f40;
    AnimPlayer_Play(q->f10, h, 0, 0x1000, o->f104 == 0 ? 2 : 8, 0);
}

void RacerAnimator_PlayTaunt(UnkObj_0202f380 *o) {
    if (o->b11b != 0) return;
    if (o->f114 == 3) {
        if (o->f110 != 0 && o->fd4 != 0 && o->f104 <= 7) {
            Play_0202f380(o, o->fd4);
            o->f104 = 7;
            o->f108 = 0x1a;
            return;
        }
        return;
    } else {
        if (o->f114 != 0) return;
        switch (Rand32_w13(&gRandom, 3)) {
        case 0:
            if (o->f110 != 0 && o->f54 != 0 && o->f104 <= 1) {
                Play_0202f380(o, o->f54);
                o->f104 = 1;
                o->f108 = 10;
                return;
            }
            break;
        case 1:
            if (o->f110 != 0 && o->f5c != 0 && o->f104 <= 1) {
                Play_0202f380(o, o->f5c);
                o->f104 = 1;
                o->f108 = 11;
                return;
            }
            break;
        case 2:
            if (o->f110 != 0 && o->f64 != 0 && o->f104 <= 1) {
                Play_0202f380(o, o->f64);
                o->f104 = 1;
                o->f108 = 12;
                return;
            }
            break;
        }
    }
}
#pragma thumb reset
