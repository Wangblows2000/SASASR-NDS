// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkRes_02064550 {
    u32 f0;
    s32 f4;
};
extern "C" UnkRes_02064550 *UiKeyframeTrack_FindParticleKeyframe(void *, s32);
extern "C" void UiKeyframeTrack_EvaluateParticle(void *, s32, void *, s32, u32, u8);

extern "C" BOOL UiParticles_SampleAnimAtLabel(W20Obj *p, s32 a, s32 b) {
    u8 buf[0x64];
    UnkRes_02064550 *r = UiKeyframeTrack_FindParticleKeyframe(p->fd4, b);
    if (r == 0) {
        return FALSE;
    }
    UiKeyframeTrack_EvaluateParticle(p->fd4, a, buf, r->f4, p->f58, p->fcf);
    p->fcc = p->f4e;
    return TRUE;
}

#pragma thumb reset
