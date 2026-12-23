// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/group.h>

#pragma thumb on
extern "C" void UiGroup_Shutdown(W19Group *g) {
    u32 i;
    for (i = 0; i < g->res->count; i++) {
        UiObjectRegistry_Destroy(gUiObjects, g->res->keys[i]);
    }
}
#pragma thumb reset
