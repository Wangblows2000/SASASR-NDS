// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/group.h>

extern "C" void UiRenderer_DrawMessageBox(W19Copy *c, W19Group *parent, W19GroupRes *res);

#pragma thumb on
extern "C" BOOL UiMessageBox_Draw(W19Group *g) {
    if (g->b0 && g->fcc != 0) {
        W19Group *p = g->parent;
        if (p != 0) {
            W19Copy *pc = &p->f30;
            if ((float)(g->f30.fb * pc->fb) == 0.0f) {
                return FALSE;
            }
            if (pc->f1e == 0) {
                return FALSE;
            }
        } else if (g->f30.fb == 0) {
            return FALSE;
        }
        UiRenderer_DrawMessageBox(&g->f30, p, g->res);
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
