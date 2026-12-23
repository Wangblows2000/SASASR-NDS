// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Entities/Lights.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/SceneLight.h"
#include "game/Entities/Entity.h"
#include "game/types.h"

typedef struct UnkStruct_02017dcc_a UnkStruct_02017dcc_a;
typedef struct UnkStruct_02017dcc_b UnkStruct_02017dcc_b;
typedef struct UnkTab_02104480 UnkTab_02104480;

struct UnkStruct_02017dcc_a { u8 pad0[0x10]; };

struct UnkStruct_02017dcc_b {
    u8 pad0[0x18];
    u8 f18[0x28];
};

struct UnkTab_02104480 { u32 f0; u32 f4; };

extern "C" void _ZdlPv(void *p);

#pragma thumb on

s32 PointLight_Init(u8 *p0) {
    ((s32 (*)(...))Entity_Init)();
    *(u16 *)((u8 *)p0 + 0x50) = 0x7c1f;
    *(u32 *)((u8 *)p0 + 0x54) = 0x64000;
    *(u32 *)((u8 *)p0 + 0x58) = 0xc8000;
    return 1;
}

void PointLight_SetFixedProperty(PointLight *p, UnkHash h, u32 v) {
    if (h.v == ((UnkHash *)&kLightPropAmbientColour)[3].v) {
        p->innerRadius = v;
    } else if (h.v == ((UnkHash *)&kLightPropAmbientColour)[2].v) {
        p->outerRadius = v;
    }
}

void PointLight_SetColourProperty(PointLight *o, UnkHash_02017d5c h, u16 v)
{
    if (h.v == (*(UnkTab_02104480 *)&kLightPropAmbientColour).f4) {
        o->colour = v;
    }
}

s32 PointLight_PostInit(void) {
    return 0;
}

s32 DirectionalLight_Init(s32 p0) {
    ((s32 (*)(...))Entity_Init)();
    *(u16 *)((u8 *)p0 + 0x50) = 0x7c1f;
    *(u16 *)((u8 *)p0 + 0x52) = 0x3def;
    return 1;
}

void DirectionalLight_Draw(void) {
}

void DirectionalLight_SetColourProperty(DirectionalLight *p, UnkHash h, u16 v) {
    if (h.v == ((UnkHash *)&kLightPropAmbientColour)[1].v) {
        p->colour = v;
    } else if (h.v == ((UnkHash *)&kLightPropAmbientColour)[0].v) {
        p->ambient = v;
    }
}
#pragma thumb reset

struct UnkStruct_02017dcc : UnkStruct_02017dcc_a, UnkStruct_02017dcc_b {
    u16 h50;
    u16 h52;
};
extern "C" SceneLight *gSceneLight;

#pragma thumb on
extern "C" int DirectionalLight_PostInit(UnkStruct_02017dcc *p) {
    gSceneLight->ambient = p->h52;
    UnkStruct_02017dcc_b &b = *p;
    SceneLight_Set(gSceneLight, (const VecFx32 *)b.f18, p->h50);
    return 0;
}

void DirectionalLight_Update(void) {
}

void DirectionalLight_GetTypeHash(NameHash *out) {
    if (!(sDirectionalLightTypeHashGuard & 1)) {
        sDirectionalLightTypeHash.hash = NameHash_FromString(&sDirectionalLightTypeHash, (const s8 *)data_0210449c);
        sDirectionalLightTypeHashGuard |= 1;
    }
    *out = sDirectionalLightTypeHash;
}

void PointLight_Update(void) {
}

s32 PointLight_GetTypeHash(u8 *p0, s32 p1) {
    u32 t0 = *(u32 *)sPointLightTypeHashGuard;
    if ((t0 & 1) == 0) {
        s32 t1 = NameHash_FromString(sPointLightTypeHash, (const s8 *)data_02104490);
        *(u32 *)sPointLightTypeHash = t1;
        u32 t2 = *(u32 *)sPointLightTypeHashGuard;
        *(u32 *)sPointLightTypeHashGuard = (t2 | 1);
    }
    u32 t3 = *(u32 *)sPointLightTypeHash;
    *(u32 *)p0 = t3;
    return t3;
}

s32 PointLight_dtor(s32 p0) {
    ((s32 (*)(...))Entity_dtorBase)();
    return (s32)p0;
}

s32 PointLight_deletingDtor(s32 p0) {
    ((s32 (*)(...))Entity_dtorBase)();
    _ZdlPv((void *)p0);
    return (s32)p0;
}

s32 DirectionalLight_dtor(s32 p0) {
    ((s32 (*)(...))Entity_dtorBase)();
    return (s32)p0;
}

s32 DirectionalLight_deletingDtor(s32 p0) {
    ((s32 (*)(...))Entity_dtorBase)();
    _ZdlPv((void *)p0);
    return (s32)p0;
}

#pragma thumb reset

