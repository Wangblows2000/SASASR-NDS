#include <nitro/types.h>
#include "engine/Model/AnimPlayer.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelAnim.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

AnimPlayer *AnimPlayer_ctor(AnimPlayer *self, u32 a) {
    int i;

    self->model = (Model *)a;
    self->currentState.frame = 0;
    self->currentState.weight = 0x1000;
    self->currentState.anim = 0;
    self->currentState.interpolate = 1;
    self->nextState.frame = 0;
    self->nextState.weight = 0x1000;
    self->nextState.anim = 0;
    self->nextState.interpolate = 1;
    self->isBlending = 0;
    self->queuedState.frame = 0;
    self->queuedState.weight = 0x1000;
    self->queuedState.anim = 0;
    self->queuedState.interpolate = 1;
    self->hasQueued = 0;
    self->defaultAnim = 0;
    if (!sByteAngleTableReady) {
        for (i = 0; i < 0x100; i++) {
            sByteAngleTable[i] = FX_Mul(i << 12, 0x65);
        }
        sByteAngleTableReady = 1;
    }
    self->current.attached = 0;
    return self;
}

void AnimPlayer_dtor(void) {
}

void AnimPlayer_Play(Obj_02004b18 *o, s32 id, s32 p2, s32 p3, s32 p4, s32 p5)
{

    if (o->f64 != 0 && o->b.id == id) {
        return;
    }
    if (o->f64 == 0 && o->a.id == id) {
        return;
    }
    if (o->f64 != 0) {
        if (o->b.active && o->b.id != 0) {
            Model_DetachAnim(o->h, &o->b.sub);
            o->b.active = 0;
        }
        if (o->a.id != 0) {
            Model_DetachAnim(o->h, &o->a.sub);
            o->a.active = 0;
        }
        MI_CpuCopy8(&o->b, &o->a, 0x20);
        o->f64 = 0;
        if (o->a.id != 0) {
            o->a.sub.frame = 0;
            o->a.sub.weight = 0x1000;
            o->a.sub.anim = (ModelAnim *)o->a.id;
            o->a.sub.interpolate = 1;
            Model_AttachAnim(o->h, (s32)&o->a.sub);
            o->a.active = 1;
        }
        o->a.sub.weight = 0x1000;
    }
    o->f64 = 1;
    o->fa8 = 0;
    o->fac = p4;
    o->b.f8 = p5;
    o->b.f0 = 0;
    o->b.f10 = 0;
    o->b.id = id;
    o->b.fc = p2;
    o->b.f14 = FX_Mul(0x800, p3);
    o->b.f18 = p3;
    o->b.active = 0;
    o->f98 = 0;
}

void AnimPlayer_SetFrame(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x14) = p1;
}

void AnimPlayer_PlayDefault(s32 p0, s32 p1) {
    AnimPlayer_Play((Obj_02004b18 *)p0, *(u32 *)((u8 *)p0 + 0x9c), 1, *(u32 *)((u8 *)p0 + 0xa4), p1, *(u32 *)((u8 *)p0 + 0xa0));
    *(u8 *)((u8 *)p0 + 0x98) = 0;
}

void AnimPlayer_SetDefault(AnimPlayer *self, u32 a, u32 b, u32 c) {
    self->defaultAnim = (ModelAnim *)a;
    self->defaultUserData = c;
    self->defaultSpeed = b;
    if (self->current.attached == 0) {
        self->current.anim = (ModelAnim *)a;
        self->current.mode = 1;
        self->current.userData = c;
        self->current.loops = 0;
        self->current.frame = 0;
        self->current.step = FX_Mul(0x800, b);
        self->current.speed = b;
        self->current.attached = 0;
        if (self->current.anim != 0) {
            self->currentState.weight = 0x1000;
            self->currentState.anim = self->current.anim;
            self->currentState.interpolate = 1;
            self->currentState.frame = 0;
            Model_AttachAnim((u8 *)(u32)self->model, (s32)&self->currentState.frame);
            self->current.attached = 1;
        }
    }
}

void AnimPlayer_Update(AnimPlayer *o)
{
    if (o->isBlending) {
        if (!o->next.attached && o->next.anim) {
            o->nextState.frame = 0;
            o->nextState.weight = 0x1000;
            o->nextState.anim = o->next.anim;
            o->nextState.interpolate = 1;
            Model_AttachAnim((u8 *)o->model, (s32)&o->nextState);
            o->next.attached = 1;
        }
        if (o->blendFrame == o->blendLength) {
            if (o->next.attached && o->next.anim) {
                Model_DetachAnim(o->model, &o->nextState);
                o->next.attached = 0;
            }
            if (o->current.anim) {
                Model_DetachAnim(o->model, &o->currentState);
                o->current.attached = 0;
            }
            MI_CpuCopy8(&o->next, &o->current, sizeof(AnimSlot));
            o->isBlending = 0;
            if (o->current.anim) {
                o->currentState.frame = 0;
                o->currentState.weight = 0x1000;
                o->currentState.anim = o->current.anim;
                o->currentState.interpolate = 1;
                Model_AttachAnim((u8 *)o->model, (s32)&o->currentState);
                o->current.attached = 1;
            }
            o->currentState.weight = 0x1000;
        } else {
            fx32 r = ((s32 (*)(s32, s32))FX_Div)(o->blendFrame << 12, o->blendLength << 12);
            if (o->snapBlend) {
                if (r > 0x800) {
                    o->currentState.weight = 0;
                    o->nextState.weight = 0x1000;
                } else {
                    o->currentState.weight = 0x1000;
                    o->nextState.weight = 0;
                }
                o->snapBlend = 0;
            } else {
                o->currentState.weight = 0x1000 - r;
                o->nextState.weight = r;
            }
        }
        o->blendFrame++;
    }
    if (o->hasQueued) {
        if (!o->isBlending && o->current.frame == 0 && o->current.loops > 0) {
            if (o->current.anim) {
                Model_DetachAnim(o->model, &o->currentState);
                o->current.attached = 0;
            }
            o->current.loops = o->queued.loops;
            o->current.anim = o->queued.anim;
            o->current.userData = o->queued.userData;
            o->current.mode = o->queued.mode;
            o->current.frame = o->queued.frame;
            o->current.step = o->queued.step;
            o->current.speed = o->queued.speed;
            o->current.attached = o->queued.attached;
            o->currentState = o->queuedState;
            if (o->current.anim) {
                o->currentState.frame = 0;
                o->currentState.weight = 0x1000;
                o->currentState.anim = o->current.anim;
                o->currentState.interpolate = 1;
                Model_AttachAnim((u8 *)o->model, (s32)&o->currentState);
                o->current.attached = 1;
            }
            o->hasQueued = 0;
        }
    } else if (!o->isBlending && o->current.mode == 0 && o->current.loops >= 1) {
        s32 len;
        s32 f8;
        if (o->current.anim) {
            Model_DetachAnim(o->model, &o->currentState);
            o->current.attached = 0;
        }
        len = o->defaultSpeed;
        f8 = o->defaultUserData;
        o->current.anim = o->defaultAnim;
        o->current.userData = f8;
        o->current.mode = 1;
        o->current.loops = 0;
        o->current.frame = 0;
        o->current.step = FX_Mul(0x800, len);
        o->current.speed = len;
        o->current.attached = 0;
        if (o->current.anim) {
            o->currentState.frame = 0;
            o->currentState.weight = 0x1000;
            o->currentState.anim = o->current.anim;
            o->currentState.interpolate = 1;
            Model_AttachAnim((u8 *)o->model, (s32)&o->currentState);
            o->current.attached = 1;
        }
    }
    {
        fx32 end;
        o->currentState.frame = o->current.frame;
        o->current.frame += o->current.step;
        end = o->current.anim->data->numFrames << 12;
        if (o->current.frame >= end) {
            if (o->current.mode == 2) {
                o->current.frame = end - 0x1000;
                o->current.loops = 1;
            } else {
                o->current.frame = 0;
                o->current.loops++;
            }
        }
    }
    if (o->isBlending) {
        fx32 end;
        o->nextState.frame = o->next.frame;
        o->next.frame += o->next.step;
        end = o->next.anim->data->numFrames << 12;
        if (o->next.frame >= end) {
            if (o->next.mode == 2) {
                o->next.frame = end - 0x1000;
                o->next.loops = 1;
            } else {
                o->next.frame = 0;
                o->next.loops++;
            }
        }
    }
}

BOOL AnimPlayer_PlayAtFrame(UnkStruct_02004f4c *self, ModelAnim *res, u32 a, u32 b, u32 c, s32 pos, u32 d) {
    UnkStruct_02004f4c_Sub *sub = NULL;
    s32 lim;

    if (self->unk64 && self->unk34.unk4 == res) {
        sub = &self->unk34;
    } else if (!self->unk64 && self->unk4.unk4 == res) {
        sub = &self->unk4;
    } else {
        lim = (res->data->numFrames - 4) << 12;
        if (a == 0 && pos < lim) {
            AnimPlayer_Play((Obj_02004b18 *)self, (s32)res, a, b, c, d);
            sub = &self->unk34;
        }
    }
    if (sub != NULL) {
        sub->unk10 = pos;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

