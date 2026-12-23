// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/textobj.h>

#pragma thumb on
extern "C" BOOL UiGouraudRect_PlayAnim(W19TextObj *o, u32 a, u32 b, u32 c, u8 d, u32 e, u8 f) {
    W19TblEnt *e1 = UiKeyframeTrack_FindGouraudKeyframe(o->fd4, a);
    W19TblEnt *e2 = UiKeyframeTrack_FindGouraudKeyframe(o->fd4, b);
    W19TblEnt *e3 = UiKeyframeTrack_FindGouraudKeyframe(o->fd4, c);
    if (e1 == NULL || e2 == NULL || e3 == NULL) {
        o->Fail();
        return FALSE;
    }
    o->fc2 = e;
    o->Set(e1->f4, e2->f4, e3->f4, d, e, f);
    return TRUE;
}
#pragma thumb reset
