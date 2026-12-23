// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/map.h>

struct UnkInfo_02063c34 {
    u32 f0;
    u32 type;
};

struct UnkStruct_02063c34 {
    u8 pad0[0xd0];
    UnkInfo_02063c34 *fd0;
};

extern "C" UnkStruct_02063c34 *UiObjectRegistry_FindText(W20Map *m, u32 key) {
    u32 k = key;
    UnkStruct_02063c34 *o = (UnkStruct_02063c34 *)W20Map_Owner(UiObjectRegistry_FindNode(m, &k));
    if (o != 0 && o->fd0->type == 0x54584554) {
        return o;
    }
    return 0;
}

#pragma thumb reset
