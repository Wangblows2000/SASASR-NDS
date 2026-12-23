// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/textobj.h>

#pragma thumb on
extern "C" BOOL UiObject_PlayAnimTo(W19TextObj *o, u32 key, u32 x) {
    W19TblEnt *e = UiKeyframeTrack_FindKeyframe(o->fd4, key);
    if (e == NULL) {
        o->Fail();
        return FALSE;
    }
    o->fc2 = 1;
    o->Set(o->f68, o->f68, e->f4, x, 1, 1);
    return TRUE;
}
#pragma thumb reset
