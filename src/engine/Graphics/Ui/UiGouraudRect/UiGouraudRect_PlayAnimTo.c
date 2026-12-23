// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/textobj.h>

#pragma thumb on
extern "C" BOOL UiGouraudRect_PlayAnimTo(W19TextObj *o, u32 key, u8 x) {
    W19TblEnt *e1;
    W19TblEnt *e2;
    W19TblEnt *e3;
    void *tbl;
    tbl = o->fd4;
    e1 = UiKeyframeTrack_FindGouraudKeyframeByFrame(tbl, o->f68);
    e2 = UiKeyframeTrack_FindGouraudKeyframeByFrame(tbl, o->f68);
    e3 = UiKeyframeTrack_FindGouraudKeyframe(tbl, key);
    if (e1 == NULL || e2 == NULL || e3 == NULL) {
        o->Fail();
        return FALSE;
    }
    o->fc2 = 1;
    o->Set(e1->f4, e2->f4, e3->f4, x, 1, 1);
    return TRUE;
}
#pragma thumb reset
