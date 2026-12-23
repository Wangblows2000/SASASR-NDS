// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
extern "C" void UiKeyframeTrack_Evaluate(void *, s32, s32, u32, u8);

extern "C" BOOL UiObject_SampleAnimAtFrame(W20Obj *p, s32 a, s32 b) {
    UiKeyframeTrack_Evaluate(p->fd4, a, b, p->f58, p->fcf);
    p->fcc = p->f4e;
    p->v45();
    return TRUE;
}

#pragma thumb reset
