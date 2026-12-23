// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/map.h>

extern "C" BOOL UiObject_IsAnimFinished(W20MapVOwner *o);

extern "C" BOOL UiObjectRegistry_IsAnimFinished(W20Map *m, u32 key) {
    W20MapVOwner *o = W20Map_Find(m, key);
    if (o != 0) {
        return UiObject_IsAnimFinished(o);
    }
    return TRUE;
}

#pragma thumb reset
