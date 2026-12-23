// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkList_02065cc8 {
    void *head;
    void *tail;
    u32 count;
};

struct UnkStruct_02065cc8 {
    u8 pad0[0x14];
    UnkList_02065cc8 lists[2];
};

extern "C" void UiDrawLayerMapNode_ctor(UnkStruct_02065cc8 *);
extern "C" void UiDrawList_ctor(UnkList_02065cc8 *);

extern "C" UnkStruct_02065cc8 *UiDrawLayer_ctor(UnkStruct_02065cc8 *p) {
    UnkList_02065cc8 *l;
    UiDrawLayerMapNode_ctor(p);
    l = p->lists;
    do {
        UiDrawList_ctor(l);
        l++;
    } while (l < p->lists + 2);
    return p;
}

#pragma thumb reset
