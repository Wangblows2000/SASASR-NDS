// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkNode_02065e58 {
    W20Obj *obj;
    UnkNode_02065e58 *next;
    UnkNode_02065e58 *prev;
};

struct UnkList_02065e58 {
    UnkNode_02065e58 *head;
    UnkNode_02065e58 *tail;
    u32 count;
};

struct UnkMgr_02065e58 {
    u8 pad0[0x14];
    UnkList_02065e58 lists[2];
};

struct UnkCmp_02065e58 {
    u32 f0;
};

extern u8 sUiDeferSort;
extern u8 gUiNeedsFullSort[];
extern u8 sHasAppended[];
extern "C" void UiDrawList_InsertionSort(UnkList_02065e58 *);
extern "C" void UiDrawList_MergeSort(UnkList_02065e58 *, UnkNode_02065e58 *, u32, UnkCmp_02065e58 *);
extern "C" void UiRenderer_Begin(void);
extern "C" void UiRenderer_End(void);
extern "C" BOOL UiObject_IsShownByAnim(W20Obj *);

extern "C" void UiDrawLayer_Draw(UnkMgr_02065e58 *m, u32 idx) {
    UnkNode_02065e58 *n;
    if (gUiNeedsFullSort[idx]) {
        UiDrawList_InsertionSort(&m->lists[idx]);
        gUiNeedsFullSort[idx] = 0;
    }
    if (sUiDeferSort && sHasAppended[idx]) {
        u32 cnt = m->lists[idx].count;
        if (cnt >= 2) {
            if (cnt < 10) {
                UiDrawList_InsertionSort(&m->lists[idx]);
            } else {
                UnkCmp_02065e58 c;
                UiDrawList_MergeSort(&m->lists[idx], m->lists[idx].head, cnt, &c);
            }
        }
        sHasAppended[idx] = 0;
    }
    UiRenderer_Begin();
    n = m->lists[idx].head;
    while (n != 0) {
        s32 r = n->obj->v13();
        UnkNode_02065e58 *cur = n;
        n = n->next;
        if (sUiDeferSort && r == 0 && !UiObject_IsShownByAnim(cur->obj) && cur->obj->b1) {
            cur->obj->v17();
        }
    }
    UiRenderer_End();
}

#pragma thumb reset
