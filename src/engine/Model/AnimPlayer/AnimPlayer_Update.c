#include <nitro/types.h>

typedef struct AnmInfo_02004c90 {
    u32 f0;
    s32 numFrames;
} AnmInfo_02004c90;

typedef struct AnmRes_02004c90 {
    u8 pad0[0xc];
    AnmInfo_02004c90 *info;
} AnmRes_02004c90;

typedef struct AnmObj_02004c90 {
    fx32 frame;
    fx32 ratio;
    AnmRes_02004c90 *res;
    u8 active;
} AnmObj_02004c90;

typedef struct Slot_02004c90 {
    s32 loops;
    AnmRes_02004c90 *res;
    s32 f8;
    s32 mode;
    fx32 frame;
    fx32 speed;
    s32 f18;
    u8 attached;
} Slot_02004c90;

typedef struct Blend_02004c90 {
    void *owner;
    Slot_02004c90 a;
    AnmObj_02004c90 aoA;
    Slot_02004c90 b;
    AnmObj_02004c90 aoB;
    u8 blending;
    Slot_02004c90 next;
    AnmObj_02004c90 aoNext;
    u8 pendingNext;
    AnmRes_02004c90 *newRes;
    s32 newF8;
    s32 newLen;
    s32 count;
    s32 total;
    u8 snap;
} Blend_02004c90;

void Model_AttachAnim(void *owner, AnmObj_02004c90 *ao);
void Model_DetachAnim(void *owner, AnmObj_02004c90 *ao);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
s32 FX_Div(s32 a, s32 b);
fx32 FX_Mul(fx32 a, fx32 b);

#pragma thumb on
void AnimPlayer_Update(Blend_02004c90 *o)
{
    if (o->blending) {
        if (!o->b.attached && o->b.res) {
            o->aoB.frame = 0;
            o->aoB.ratio = 0x1000;
            o->aoB.res = o->b.res;
            o->aoB.active = 1;
            Model_AttachAnim(o->owner, &o->aoB);
            o->b.attached = 1;
        }
        if (o->count == o->total) {
            if (o->b.attached && o->b.res) {
                Model_DetachAnim(o->owner, &o->aoB);
                o->b.attached = 0;
            }
            if (o->a.res) {
                Model_DetachAnim(o->owner, &o->aoA);
                o->a.attached = 0;
            }
            MI_CpuCopy8(&o->b, &o->a, sizeof(Slot_02004c90));
            o->blending = 0;
            if (o->a.res) {
                o->aoA.frame = 0;
                o->aoA.ratio = 0x1000;
                o->aoA.res = o->a.res;
                o->aoA.active = 1;
                Model_AttachAnim(o->owner, &o->aoA);
                o->a.attached = 1;
            }
            o->aoA.ratio = 0x1000;
        } else {
            fx32 r = FX_Div(o->count << 12, o->total << 12);
            if (o->snap) {
                if (r > 0x800) {
                    o->aoA.ratio = 0;
                    o->aoB.ratio = 0x1000;
                } else {
                    o->aoA.ratio = 0x1000;
                    o->aoB.ratio = 0;
                }
                o->snap = 0;
            } else {
                o->aoA.ratio = 0x1000 - r;
                o->aoB.ratio = r;
            }
        }
        o->count++;
    }
    if (o->pendingNext) {
        if (!o->blending && o->a.frame == 0 && o->a.loops > 0) {
            if (o->a.res) {
                Model_DetachAnim(o->owner, &o->aoA);
                o->a.attached = 0;
            }
            o->a.loops = o->next.loops;
            o->a.res = o->next.res;
            o->a.f8 = o->next.f8;
            o->a.mode = o->next.mode;
            o->a.frame = o->next.frame;
            o->a.speed = o->next.speed;
            o->a.f18 = o->next.f18;
            o->a.attached = o->next.attached;
            o->aoA = o->aoNext;
            if (o->a.res) {
                o->aoA.frame = 0;
                o->aoA.ratio = 0x1000;
                o->aoA.res = o->a.res;
                o->aoA.active = 1;
                Model_AttachAnim(o->owner, &o->aoA);
                o->a.attached = 1;
            }
            o->pendingNext = 0;
        }
    } else if (!o->blending && o->a.mode == 0 && o->a.loops >= 1) {
        s32 len;
        s32 f8;
        if (o->a.res) {
            Model_DetachAnim(o->owner, &o->aoA);
            o->a.attached = 0;
        }
        len = o->newLen;
        f8 = o->newF8;
        o->a.res = o->newRes;
        o->a.f8 = f8;
        o->a.mode = 1;
        o->a.loops = 0;
        o->a.frame = 0;
        o->a.speed = FX_Mul(0x800, len);
        o->a.f18 = len;
        o->a.attached = 0;
        if (o->a.res) {
            o->aoA.frame = 0;
            o->aoA.ratio = 0x1000;
            o->aoA.res = o->a.res;
            o->aoA.active = 1;
            Model_AttachAnim(o->owner, &o->aoA);
            o->a.attached = 1;
        }
    }
    {
        fx32 end;
        o->aoA.frame = o->a.frame;
        o->a.frame += o->a.speed;
        end = o->a.res->info->numFrames << 12;
        if (o->a.frame >= end) {
            if (o->a.mode == 2) {
                o->a.frame = end - 0x1000;
                o->a.loops = 1;
            } else {
                o->a.frame = 0;
                o->a.loops++;
            }
        }
    }
    if (o->blending) {
        fx32 end;
        o->aoB.frame = o->b.frame;
        o->b.frame += o->b.speed;
        end = o->b.res->info->numFrames << 12;
        if (o->b.frame >= end) {
            if (o->b.mode == 2) {
                o->b.frame = end - 0x1000;
                o->b.loops = 1;
            } else {
                o->b.frame = 0;
                o->b.loops++;
            }
        }
    }
}
#pragma thumb reset
