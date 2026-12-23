// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w7/vcls.h>
struct UnkClass_020239f0 : VCls {
    u32 f4;
    u8 *f8;
};
extern "C" u8 *gRace;
extern "C" void Race_SetState(void *, s32);
extern "C" void Hud_HideOverlays(void *);
#pragma thumb on
extern "C" void NetMode_Update(UnkClass_020239f0 *p) {
    if (p->f8[0xacc] != 0) {
        p->v7c();
        Race_SetState(gRace, 3);
        Hud_HideOverlays(*(void **)(gRace + 0x4c));
    }
    p->v78();
}
#pragma thumb reset
