// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/map.h>

extern "C" W20MapVOwner *UiObjectRegistry_Find(W20Map *m, u32 key) {
    return static_cast<W20MapVOwner *>(UiObjectRegistry_FindNode(m, &key));
}

#pragma thumb reset
