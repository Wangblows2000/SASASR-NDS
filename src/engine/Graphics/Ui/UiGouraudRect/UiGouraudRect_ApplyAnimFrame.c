// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/textobj.h>

#pragma thumb on
extern "C" void UiGouraudRect_ApplyAnimFrame(W19TextObj *o) {
    UiKeyframeTrack_EvaluateGouraud(o->fd4, o->f30, o->f11c, o->f68, o->f58, o->fcf);
    o->fcc = o->f4e;
    o->Update();
}
#pragma thumb reset
