// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/textobj.h>

#pragma thumb on
extern "C" BOOL UiGouraudRect_SampleAnimAtLabel(W19TextObj *o, void *a, u32 key) {
    u8 buf[0x38];
    W19TblEnt *e = UiKeyframeTrack_FindGouraudKeyframe(o->fd4, key);
    if (e == NULL) {
        return FALSE;
    }
    UiKeyframeTrack_EvaluateGouraud(o->fd4, a, buf, e->f4, o->f58, o->fcf);
    o->fcc = o->f4e;
    return TRUE;
}
#pragma thumb reset
