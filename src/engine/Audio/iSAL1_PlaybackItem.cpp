// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL1_PlaybackItem.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/AudioMemory.h"
#include "engine/Audio/iSAL1_AudioManager.h"
#include "engine/Audio/iSAL1_Group.h"
#include "engine/Audio/iSAL1_Item.h"
#include "libs/MSL/common/mem.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct UnkQuad_02059804 UnkQuad_02059804;
typedef struct UnkSave_02059804 UnkSave_02059804;

struct UnkQuad_02059804 {
    u8 b[4];
};

struct UnkSave_02059804 {
    u8 name[0x20];
    UnkQuad_02059804 f20;
    UnkQuad_02059804 f24;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

s32 iSAL1_PlaybackItem_ctorName(u8 *p0, s32 p1, s32 p2) {
    ((s32 (*)(...))iSAL1_Item_ctorName)(p0, p1);
    *(u32 *)p0 = (u32)iSAL1_PlaybackItem_vtable;
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    *(u32 *)((u8 *)p0 + 0x44) = 0;
    *(u32 *)((u8 *)p0 + 0x48) = 0;
    *(u32 *)((u8 *)p0 + 0x4c) = 0;
    *(u32 *)((u8 *)p0 + 0x50) = 0;
    *(u32 *)((u8 *)p0 + 0x54) = 0;
    s32 t0 = ((s32 (*)(...))Audio_HashString)(data_0210989c);
    *(u32 *)((u8 *)p0 + 0x28) = t0;
    iSAL1_PlaybackItem_SetDefaults((UnkStruct_02059538_iSAL1_PlaybackItem_SetDefaults *)p0);
    *(u32 *)((u8 *)p0 + 0x68) = p2;
    return (s32)p0;
}

s32 iSAL1_PlaybackItem_ctorId(u8 *p0, s32 p1, s32 p2) {
    ((s32 (*)(...))iSAL1_Item_ctorId)(p0, p1);
    *(u32 *)p0 = (u32)iSAL1_PlaybackItem_vtable;
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    *(u32 *)((u8 *)p0 + 0x44) = 0;
    *(u32 *)((u8 *)p0 + 0x48) = 0;
    *(u32 *)((u8 *)p0 + 0x4c) = 0;
    *(u32 *)((u8 *)p0 + 0x50) = 0;
    *(u32 *)((u8 *)p0 + 0x54) = 0;
    s32 t0 = ((s32 (*)(...))Audio_HashString)(data_0210989c);
    *(u32 *)((u8 *)p0 + 0x28) = t0;
    iSAL1_PlaybackItem_SetDefaults((UnkStruct_02059538_iSAL1_PlaybackItem_SetDefaults *)p0);
    *(u32 *)((u8 *)p0 + 0x68) = p2;
    return (s32)p0;
}

s32 iSAL1_PlaybackItem_dtor(s32 p0) {
    ((s32 (*)(...))iSAL1_Item_dtorBase)(p0);
    return (s32)p0;
}

s32 iSAL1_PlaybackItem_deletingDtor(s32 p0) {
    ((s32 (*)(...))iSAL1_Item_dtorBase)(p0);
    _ZdlPv((void *)p0);
    return (s32)p0;
}

s32 iSAL1_PlaybackItem_dtorBase(s32 p0) {
    ((s32 (*)(...))iSAL1_Item_dtorBase)(p0);
    return (s32)p0;
}

#pragma thumb reset

struct Fx_02059538 {
    s32 v;
    Fx_02059538() {}
    Fx_02059538(s32 a) : v(a) {}
    Fx_02059538 &operator=(const Fx_02059538 &o) { v = o.v; return *this; }
};

struct Vec_02059538 {
    Fx_02059538 x, y, z;
    Vec_02059538() {}
    Vec_02059538(s32 a, s32 b, s32 c) : x(a), y(b), z(c) {}
};

struct UnkStruct_02059538_iSAL1_PlaybackItem_SetDefaults {
    u8 pad0[0x30];
    s32 f30;
    s32 f34;
    u8 f38;
    u8 pad39[3];
    s32 f3c;
    Vec_02059538 f40;
    Vec_02059538 f4c;
    s32 f58;
    s32 f5c;
    s32 f60;
    s32 f64;
    u8 pad68[4];
    u16 f6c;
    u16 f6e;
    u8 f70;
    u8 f71;
    u8 f72;
    u8 f73;
    u8 f74;
    u8 f75;
    u8 pad76[2];
    s32 f78;
};

#pragma thumb on
#pragma opt_propagation off

extern "C" void iSAL1_PlaybackItem_SetDefaults(UnkStruct_02059538_iSAL1_PlaybackItem_SetDefaults *o)
{
    fx32 one;
    o->f38 = 1;
    o->f6e = 0;
    one = 0x1000;
    o->f70 = 0;
    o->f71 = 0;
    o->f72 = 0;
    o->f73 = 0;
    o->f74 = 0;
    o->f75 = 0;
    o->f58 = 0xa000;
    o->f5c = 0x64000;
    o->f3c = one;
    o->f40 = Vec_02059538(0, 0, 0);
    o->f4c = Vec_02059538(0, 0, 0);
    o->f60 = 0;
    o->f30 = 0;
    o->f6c = 0;
    o->f64 = one;
    o->f78 = 0;
    o->f34 = 0;
}
#pragma thumb reset
#pragma opt_propagation reset

#pragma thumb on

s32 iSAL1_PlaybackItem_SetGroup(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x30) = p1;
    return 0;
}

s32 iSAL1_PlaybackItem_SetVolume(s32 p0, s32 p1) {
    if ((s32)p1 != *(u16 *)((u8 *)p0 + 0x6e)) {
        *(u16 *)((u8 *)p0 + 0x6e) = p1;
        *(u8 *)((u8 *)p0 + 0x71) = 1;
    }
    return 0;
}

s32 iSAL1_PlaybackItem_SetFreqOffset(u8 *p0, u8 *p1) {
    *(u32 *)((u8 *)p0 + 0x3c) = *(u32 *)p1;
    *(u8 *)((u8 *)p0 + 0x72) = 1;
    return 0;
}

s32 iSAL1_PlaybackItem_SetPosition(u8 *p0, u8 *p1, u8 *p2) {
    *(u32 *)((u8 *)p0 + 0x40) = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0x44) = *(u32 *)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0x48) = *(u32 *)((u8 *)p1 + 0x8);
    *(u32 *)((u8 *)p0 + 0x4c) = *(u32 *)p2;
    *(u32 *)((u8 *)p0 + 0x50) = *(u32 *)((u8 *)p2 + 0x4);
    *(u32 *)((u8 *)p0 + 0x54) = *(u32 *)((u8 *)p2 + 0x8);
    *(u8 *)((u8 *)p0 + 0x74) = 1;
    return 0;
}

s32 iSAL1_PlaybackItem_SetPan(u8 *p0, u8 *p1) {
    *(u32 *)((u8 *)p0 + 0x60) = *(u32 *)p1;
    *(u8 *)((u8 *)p0 + 0x75) = 1;
    return 0;
}

s32 iSAL1_PlaybackItem_SetMuted(s32 p0, s32 p1) {
    if (*(u8 *)((u8 *)p0 + 0x70) != (s32)p1) {
        *(u8 *)((u8 *)p0 + 0x71) = 1;
    }
    *(u8 *)((u8 *)p0 + 0x70) = p1;
    return 0;
}

s32 iSAL1_PlaybackItem_SetMinMaxDistance(u8 *p0, u8 *p1, u8 *p2) {
    s32 t0 = *(u32 *)p1;
    s32 v1 = 0;
    if (t0 != *(u32 *)((u8 *)p0 + 0x58)) {
        *(u32 *)((u8 *)p0 + 0x58) = t0;
        v1 = 1;
    }
    s32 t2 = *(u32 *)p2;
    s32 v3 = v1;
    if (t2 != *(u32 *)((u8 *)p0 + 0x5c)) {
        *(u32 *)((u8 *)p0 + 0x5c) = t2;
        v3 = 1;
    }
    if (v3 == 1) {
        *(u8 *)((u8 *)p0 + 0x74) = 1;
    }
    return 0;
}

s32 iSAL1_PlaybackItem_SetChannelData(u8 *p0, s32 p1) {
    if ((s32)p1 != 0) {
        *(u32 *)((u8 *)p0 + 0x34) = p1;
        return 0;
    }
    return 1;
}

s32 iSAL1_PlaybackItem_SetPlaybackType(s32 p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x38) = p1;
    return 0;
}

s32 iSAL1_PlaybackItem_GetPlaybackType(s32 p0) {
    return *(s8 *)((u8 *)p0 + 0x38);
}

s32 iSAL1_PlaybackItem_ApplyVolume(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x34) == 0) {
        return 1;
    }
    *(u8 *)((u8 *)p0 + 0x71) = 0;
    return 0;
}

s32 iSAL1_PlaybackItem_ApplyPosition(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x34) == 0) {
        return 1;
    }
    *(u8 *)((u8 *)p0 + 0x74) = 0;
    return 0;
}

s32 iSAL1_PlaybackItem_ApplyFreq(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x34) == 0) {
        return 1;
    }
    *(u8 *)((u8 *)p0 + 0x72) = 0;
    return 0;
}

s32 iSAL1_PlaybackItem_ApplyPan(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x34) == 0) {
        return 1;
    }
    *(u8 *)((u8 *)p0 + 0x75) = 0;
    return 0;
}

s32 iSAL1_PlaybackItem_GetVolume(s32 p0) {
    return *(u16 *)((u8 *)p0 + 0x6e);
}

void iSAL1_PlaybackItem_GetFinalFrequency(u8 *p0, u8 *p1) {
    s32 t0 = FX_Mul(*(u32 *)((u8 *)p1 + 0x3c), *(u32 *)((u8 *)p1 + 0x64));
    *(u32 *)p0 = t0;
}

s32 iSAL1_PlaybackItem_Play(u8 *p0) {
    ((s32 (*)(...))iSAL1_PlaybackItem_UpdateFromGroups)(p0);
    if (*(u32 *)((u8 *)p0 + 0x34) == 0) {
        return 1;
    }
    return 0;
}

s32 iSAL1_PlaybackItem_Stop(void) {
    return 0;
}

s32 iSAL1_PlaybackItem_Pause(void) {
    return 0;
}

s32 iSAL1_PlaybackItem_Resume(void) {
    return 0;
}

s32 iSAL1_PlaybackItem_Update(s32 p0, s32 dt) {
    ((s32 (*)(...))iSAL1_Item_Update)(p0, dt);
    iSAL1_PlaybackItem_UpdateFromGroups((UnkObj_0205971c *)p0);
    return 0;
}

struct UnkNode_0205971c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual u16 v0c();       /* 0x30 */
    u8 pad4[0x38];
    s32 f3c;
    u8 pad40[0x30];
    u8 f70;
};

struct UnkObj_0205971c {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10();
    virtual void v11();      /* 0x44 */
    virtual void v12();      /* 0x48 */
    virtual void v13();      /* 0x4c */
    virtual void v14();      /* 0x50 */
    u8 pad4[0x2c];
    UnkNode_0205971c *f30;
    u8 pad34[0x30];
    s32 f64;
    void *f68;
    u16 f6c;
    u8 pad6e[3];
    u8 f71;
    u8 f72;
    u8 pad73;
    u8 f74;
    u8 f75;
};

static inline void Chk_0205971c(UnkNode_0205971c *n, u8 *full) {
    if (n->f70 == 1) {
        *full = TRUE;
    }
}

static inline UnkNode_0205971c *Head_0205971c(UnkObj_0205971c *o) {
    return o->f30;
}

extern "C" {

s32 iSAL1_PlaybackItem_UpdateFromGroups(UnkObj_0205971c *o) {
    u8 full = FALSE;
    u16 total = 0;
    s32 scale = 0x1000;
    UnkNode_0205971c *n;
    s32 tmp;
    s32 r;
    if ((n = Head_0205971c(o)) != NULL) {
        while (n != NULL) {
            Chk_0205971c(n, &full);
            total += n->v0c();
            scale = FX_Mul(scale, n->f3c);
            n = (UnkNode_0205971c *)iSAL1_Group_GetParent((u8 *)n);
        }
    }
    total += ((u16 (*)(void *))iSAL1_AudioManager_GetMasterAttenuation)(o->f68);
    ((void (*)(s32 *, void *))iSAL1_AudioManager_GetMasterFrequency)(&tmp, o->f68);
    r = FX_Mul(scale, tmp);
    if (full == TRUE) {
        total = 10000;
    }
    if (total != o->f6c) {
        o->f6c = total;
        o->f71 = 1;
    }
    if (o->f64 != r) {
        o->f64 = r;
        o->f72 = 1;
    }
    if (o->f71) {
        o->v11();
    }
    if (o->f75) {
        o->v14();
    }
    if (o->f72) {
        o->v12();
    }
    if (o->f74) {
        o->v13();
    }
    return 0;
}
}

s32 iSAL1_PlaybackItem_Serialise(iSAL1_Item *o, void **out, s32 *size) {
    void *sub;
    s32 subsz;
    s32 ret = 1;
    u8 *buf;
    UnkSave_02059804 *s;
    iSAL1_Item_Serialise(o, &sub, &subsz);
    buf = (u8 *)((void * (*)(s32, s32, s32))Audio_Alloc)(1, subsz + 0x28, 0);
    if (buf == NULL) {
        *out = NULL;
        *size = 0;
        return ret;
    }
    memcpy(buf, sub, subsz);
    s = (UnkSave_02059804 *)(buf + subsz);
    memcpy(s->name, ((u8 *)&o->name), 0x20);
    {
        u8 *d = s->f20.b;
        u8 *src = (*(UnkQuad_02059804 *)&o->id).b;
        d[0] = src[0]; d[1] = src[1]; d[2] = src[2]; d[3] = src[3];
    }
    {
        u8 *d = s->f24.b;
        u8 *src = (*(UnkQuad_02059804 *)&o->typeId).b;
        d[0] = src[0]; d[1] = src[1]; d[2] = src[2]; d[3] = src[3];
    }
    *out = buf;
    *size = (u8 *)(s + 1) - buf;
    return 0;
}

s32 iSAL1_PlaybackItem_unk_0205989c(void) {
    return 0;
}

#pragma thumb reset

