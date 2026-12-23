// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/textobj.h>

#pragma thumb on
extern "C" BOOL UiGouraudRect_SetAnimProgress(W19TextObj *o, u32 a, u32 b, float t) {
    W19TblEnt *e1 = UiKeyframeTrack_FindGouraudKeyframe(o->fd4, a);
    W19TblEnt *e2 = UiKeyframeTrack_FindGouraudKeyframe(o->fd4, b);
    if (e1 == NULL || e2 == NULL) {
        o->Fail();
        return FALSE;
    } else {
        float f1 = (float)e1->f4;
        float f2 = (float)e2->f4;
        s32 v = (s32)(f1 + t * (f2 - f1));
        o->Set(v, v, v, 0, 1, 1);
        return TRUE;
    }
}
#pragma thumb reset
