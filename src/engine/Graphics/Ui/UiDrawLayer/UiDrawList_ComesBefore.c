// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkDef_02065fc4 {
    u32 f0;
};

struct UnkObj_02065fc4 {
    W20_VTABLE
    u8 pad4[0x50];
    s32 f54;
    u8 pad58[0xd0 - 0x58];
    UnkDef_02065fc4 *fd0;
};

struct UnkNode_02065fc4 {
    UnkObj_02065fc4 *obj;
};

extern "C" BOOL UiDrawList_ComesBefore(UnkNode_02065fc4 *a, UnkNode_02065fc4 *b) {
    UnkObj_02065fc4 *oa = a->obj;
    u32 ka = oa != 0 ? oa->fd0->f0 : 0;
    UnkObj_02065fc4 *ob = b->obj;
    u32 kb = ob != 0 ? ob->fd0->f0 : 0;
    s32 pa = oa != 0 ? oa->f54 : 0;
    s32 pb = ob != 0 ? ob->f54 : 0;
    u32 va = oa != 0 ? oa->v32() : 0;
    u32 vb = b->obj != 0 ? b->obj->v32() : 0;
    if (va >= vb && !(va == vb && pa < pb) && !(va == vb && pa == pb && ka > kb)) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
