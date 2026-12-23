// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_02016ba8 {
    u32 v;
};

struct VObj_02016ba8 {
    virtual void v0();
    virtual void Delete();
};

extern "C" {

extern VObj_02016ba8 *gRace;
extern void *data_027e0068;
extern char data_0210419c[];
extern char data_02104170[];
extern void *gResourceManager;
extern void *gMinimap;
extern void *gSceneLight;
extern void *gRaceParams;
extern VObj_02016ba8 *gSignalStrengthIcon;

void ProjectilePool_dtor(void *p);
void _ZdlPv(void *p);
void Minimap_dtor(void *p);
void SceneLight_dtor(void *p);
void RaceParams_Unload(void *p);
u32 NameHash_FromString(Hash_02016ba8 *h, const char *s);
void ResourceManager_UnloadPackage(void *mgr, Hash_02016ba8 h);
void MainLoop_DestroyRaceObjects(void);

}

#pragma thumb on

void MainLoop_DestroyRaceObjects(void)
{
    Hash_02016ba8 h1;
    Hash_02016ba8 h2;
    void *p;

    if (gRace != 0) {
        gRace->Delete();
    }
    gRace = 0;
    p = data_027e0068;
    if (p != 0) {
        ProjectilePool_dtor(p);
        _ZdlPv(p);
    }
    data_027e0068 = 0;
    h1.v = NameHash_FromString(&h1, data_0210419c);
    ResourceManager_UnloadPackage(gResourceManager, h1);
    p = gMinimap;
    if (p != 0) {
        Minimap_dtor(p);
        _ZdlPv(p);
    }
    gMinimap = 0;
    h2.v = NameHash_FromString(&h2, data_02104170);
    ResourceManager_UnloadPackage(gResourceManager, h2);
    p = gSceneLight;
    if (p != 0) {
        SceneLight_dtor(p);
        _ZdlPv(p);
    }
    gSceneLight = 0;
    RaceParams_Unload(gRaceParams);
    _ZdlPv(gRaceParams);
    gRaceParams = 0;
    if (gSignalStrengthIcon != 0) {
        if (gSignalStrengthIcon != 0) {
            gSignalStrengthIcon->Delete();
        }
        gSignalStrengthIcon = 0;
    }
}

#pragma thumb reset
