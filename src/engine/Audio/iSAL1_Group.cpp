// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL1_Group.h"
#include "engine/Audio/iSAL1_Item.h"
#include "engine/Audio/iSAL1_PlaybackItem.h"

extern "C" void _ZdlPv(void *p);

#pragma thumb on

struct Obj_02058e10 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15();
    virtual void v16(); /* 0x58 */
};

extern "C" {

Obj_02058e10 *iSAL1_Group_ctor(Obj_02058e10 *o, s32 a, s32 b) {
    iSAL1_PlaybackItem_ctorId((u8 *)o, a, b);
    *(void **)o = iSAL1_Group_vtable;
    o->v16();
    return o;
}
}

s32 iSAL1_Group_dtor(s32 p0) {
    ((s32 (*)(...))iSAL1_PlaybackItem_dtorBase)(p0);
    return (s32)p0;
}

s32 iSAL1_Group_deletingDtor(s32 p0) {
    ((s32 (*)(...))iSAL1_PlaybackItem_dtorBase)(p0);
    _ZdlPv((void *)p0);
    return (s32)p0;
}

void iSAL1_Group_Reset(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x80) = 0;
    *(u16 *)((u8 *)p0 + 0x84) = 0;
    *(u32 *)((u8 *)p0 + 0x7c) = 0;
    *(u16 *)((u8 *)p0 + 0x88) = 0;
    *(u16 *)((u8 *)p0 + 0x86) = 0;
}

s32 iSAL1_Group_GetVolume(s32 p0) {
    return ((u32)((*(u16 *)((u8 *)p0 + 0x6e) + *(u16 *)((u8 *)p0 + 0x84)) << 0x10) >> 0x10);
}

s32 iSAL1_Group_FadeVolume(iSAL1_Group *o, u16 v, s32 n) {
    o->fadeTarget = v;
    if (n == 0) {
        o->fadeCurrent = v;
    } else {
        o->fadeStep = -(o->fadeCurrent - o->fadeTarget) / n;
    }
    return 0;
}

s32 iSAL1_Group_SetParent(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x7c) = p1;
    *(u32 *)((u8 *)p1 + 0x80) = (u32)p0;
    return 0;
}

s32 iSAL1_Group_GetParent(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x7c);
}

s32 iSAL1_Group_Update(iSAL1_Group *o, s32 a) {
    u16 cur = o->fadeCurrent;
    u16 tgt = o->fadeTarget;
    if (tgt != cur) {
        s16 step = o->fadeStep;
        s32 nv = cur + step;
        if (step != 0) {
            if (step > 0) {
                if (nv >= tgt) {
                    nv = tgt;
                    o->fadeStep = 0;
                }
            } else {
                if (nv <= tgt) {
                    nv = tgt;
                    o->fadeStep = 0;
                }
            }
        }
        o->fadeCurrent = nv;
    }
    iSAL1_Item_Update((u8 *)o, a);
    return 0;
}
#pragma thumb reset

