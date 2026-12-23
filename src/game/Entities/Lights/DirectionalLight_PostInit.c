// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkStruct_02017dcc_a { u8 pad0[0x10]; };
struct UnkStruct_02017dcc_b {
    u8 pad0[0x18];
    u8 f18[0x28];
};
struct UnkStruct_02017dcc : UnkStruct_02017dcc_a, UnkStruct_02017dcc_b {
    u16 h50;
    u16 h52;
};
struct UnkStruct_02115114 {
    u8 pad0[0xe];
    u16 he;
};
extern "C" UnkStruct_02115114 *gSceneLight;
extern "C" void SceneLight_Set(UnkStruct_02115114 *p, void *a, u16 b);

#pragma thumb on
extern "C" int DirectionalLight_PostInit(UnkStruct_02017dcc *p) {
    gSceneLight->he = p->h52;
    UnkStruct_02017dcc_b &b = *p;
    SceneLight_Set(gSceneLight, b.f18, p->h50);
    return 0;
}
#pragma thumb reset
