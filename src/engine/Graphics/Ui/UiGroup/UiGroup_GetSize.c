// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/group.h>

#pragma thumb on
extern "C" s32 UiGroup_GetSize(W19Group *g) {
    u32 i;
    s32 total = 0;
    total += sizeof(W19Group);
    for (i = 0; i < g->res->count; i++) {
        total += g->children[i]->GetSize();
    }
    return total;
}
#pragma thumb reset
