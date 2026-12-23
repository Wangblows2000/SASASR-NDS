// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/group.h>

#pragma thumb on
extern "C" BOOL UiGroup_IsShownByAnim(W19Group *g) {
    if (g->parent != NULL) {
        if (g->fcc == 0) {
            return FALSE;
        }
        return UiGroup_IsShownByAnim(g->parent);
    }
    if (g->fcc != 0) {
        return TRUE;
    } else {
        return FALSE;
    }
}
#pragma thumb reset
