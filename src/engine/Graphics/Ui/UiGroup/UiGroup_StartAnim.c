// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/group.h>

extern "C" void UiObject_StartAnim(W19Group *g, u32 a, u32 b, u32 c, u32 d, u32 e, u8 f);

#pragma thumb on
extern "C" void UiGroup_StartAnim(W19Group *g, u32 a, u32 b, u32 c, u32 d, u32 e, u8 f) {
    u32 i;
    UiObject_StartAnim(g, a, b, c, d, e, f);
    if (f) {
        for (i = 0; i < g->res->count; i++) {
            W19Child *ch = g->children[i];
            if (ch != NULL) {
                ch->Set(g->f5c, g->f64, g->f60, d, e, 1);
            }
        }
    }
    g->shown = 1;
}
#pragma thumb reset
