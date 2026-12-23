// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on

struct UnkLink_02064b48 {
    W20Obj *obj;
    UnkLink_02064b48 *next;
};

struct UnkList_02064b48 {
    u32 f0;
    UnkLink_02064b48 *head;
};

extern "C" void UiSceneManager_Update(UnkList_02064b48 *l) {
    UnkLink_02064b48 *n = l->head;
    while (n != 0) {
        UnkLink_02064b48 *next = n->next;
        n->obj->v12();
        n = next;
    }
}

#pragma thumb reset
