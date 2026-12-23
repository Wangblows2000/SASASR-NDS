// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkList_02118c0c {
    u32 f0;
    W20Node *head;
    W20Node *tail;
};
extern UnkList_02118c0c gUiSceneManager;

extern "C" void UiObject_AddToUpdateList(W20Obj *p) {
    if (!p->b2 && !p->b5) {
        if (gUiSceneManager.tail == 0) {
            gUiSceneManager.head = &p->node;
            gUiSceneManager.tail = &p->node;
            p->node.next = 0;
            p->node.prev = 0;
        } else {
            p->node.next = 0;
            p->node.prev = gUiSceneManager.tail;
            gUiSceneManager.tail->next = &p->node;
            gUiSceneManager.tail = &p->node;
        }
        p->b2 = 1;
    }
}

#pragma thumb reset
