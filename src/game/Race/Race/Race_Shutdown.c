// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_02030cd8 {
    virtual void v0(); virtual void v1();
};

struct UnkStruct_02030cd8 {
    u8 pad0[4];
    UnkObj_02030cd8 *f4;
    u8 pad8[0x48 - 8];
    void *f48;
    UnkObj_02030cd8 *f4c;
    void *f50;
    void *f54;
    UnkObj_02030cd8 *f58;
    void *f5c;
    UnkObj_02030cd8 *f60;
};

extern "C" {

extern UnkObj_02030cd8 *sWeatherParticles;
extern void *data_027e0060;

void EntityManager_DestroyAll(void *);
void EntityShadow_FreeResources(void);
void FireworkQuad_FreeResources(void);
void PauseMenu_dtor(void *);
void NetErrorMenu_dtor(void *);
void MissionEndMessages_dtor(void *);
void CameraManager_dtor(void *);
void _ZdlPv(void *);

void Race_Shutdown(UnkStruct_02030cd8 *o)
{
    void *p;
    if (sWeatherParticles != NULL) {
        sWeatherParticles->v1();
    }
    sWeatherParticles = 0;
    if (o->f4 != NULL) {
        o->f4->v1();
    }
    EntityManager_DestroyAll(data_027e0060);
    EntityShadow_FreeResources();
    FireworkQuad_FreeResources();
    p = o->f50;
    if (p != NULL) {
        PauseMenu_dtor(p);
        _ZdlPv(p);
    }
    p = o->f54;
    if (p != NULL) {
        NetErrorMenu_dtor(p);
        _ZdlPv(p);
    }
    p = o->f5c;
    if (p != NULL) {
        MissionEndMessages_dtor(p);
        _ZdlPv(p);
    }
    if (o->f58 != NULL) {
        o->f58->v1();
    }
    if (o->f4c != NULL) {
        o->f4c->v1();
    }
    if (o->f60 != NULL) {
        o->f60->v1();
    }
    p = o->f48;
    if (p != NULL) {
        CameraManager_dtor(p);
        _ZdlPv(p);
    }
}

}

#pragma thumb reset
