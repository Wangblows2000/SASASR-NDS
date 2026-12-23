// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiDrawLayer.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#ifdef PLATFORM_DC
#include "dc_vram.h"
#endif

typedef struct UnkCmp_02065e58 UnkCmp_02065e58;
typedef struct UnkDef_02065fc4 UnkDef_02065fc4;
typedef struct UnkNode_02065f48 UnkNode_02065f48;

struct UnkCmp_02065e58 {
    u32 f0;
};

struct UnkDef_02065fc4 {
    u32 f0;
};

struct UnkNode_02065f48 {
    void *obj;
    UnkNode_02065f48 *next;
    UnkNode_02065f48 *prev;
};

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#define W20_V8(a) virtual s32 v##a##0(...); virtual s32 v##a##1(...); virtual s32 v##a##2(...); virtual s32 v##a##3(...); \
    virtual s32 v##a##4(...); virtual s32 v##a##5(...); virtual s32 v##a##6(...); virtual s32 v##a##7(...);
#define W20_VTABLE \
    W20_V8(0) W20_V8(1) W20_V8(2) W20_V8(3) W20_V8(4) W20_V8(5) W20_V8(6) W20_V8(7)

struct W20Obj {
    W20_VTABLE
    u8 pad4[0x20];
    W20Node node;      /* +0x24 */
    u8 f30[0xb];       /* +0x30 */
    u8 f3b;
    s32 f3c;
    s32 f40;
    u8 pad44[0xa];
    u16 f4e;
    u8 pad50[8];
    u32 f58;
    s32 f5c;
    s32 f60;
    s32 f64;
    s32 f68;
    u8 pad6c[0xc2 - 0x6c];
    u16 fc2;
    u8 padc4[4];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;         /* +0xce */
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 fcf : 8;        /* +0xcf */
    u8 padd0[4];
    void *fd4;
    struct W20Obj *fd8;
    u8 paddc[4];
    struct W20Obj *fe0;
    u8 pade4[4];
    u8 *fe8;
    u8 padec[0xc];
    u8 ff8[4];
    u8 padfc[0x148 - 0xfc];
    s32 f148;
    s32 f14c;
};

#pragma thumb on

extern "C" UiDrawLayer *UiDrawLayer_ctor(UiDrawLayer *p) {
    UiDrawList *l;
    UiDrawLayerMapNode_ctor((u8 *)p);
    l = p->lists;
    do {
        UiDrawList_ctor((u8 *)l);
        l++;
    } while (l < p->lists + 2);
    return p;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiDrawLayerMapNode_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
}

void UiDrawList_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
}

void UiDrawLayer_dtor(void) {
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on

extern "C" void UiDrawLayer_Add(UiDrawLayer *p, UnkObj_02065d04 *o) {
    s32 k = 0;
    if (o->mode != 1) {
        k = 1;
    }
    if (sUiDeferSort == 0) {
        UnkNode_02065d04 *nx;
        UnkNode_02065d04 *pv;
        UiDrawList_Append((u8 *)&p->lists[k], (u8 *)&o->node);
        nx = o->node.next;
        pv = o->node.prev;
        if (nx != NULL && UiDrawList_ComesBefore((UnkNode_02065fc4_UiDrawList_ComesBefore *)&o->node, (UnkNode_02065fc4_UiDrawList_ComesBefore *)nx)) {
            do {
                o->node.next = nx->next;
                nx->next = &o->node;
                if (o->node.next != NULL) {
                    o->node.next->prev = &o->node;
                } else {
                    p->lists[k].head = (UiListNode *)&o->node;
                }
                nx->prev = o->node.prev;
                o->node.prev = nx;
                if (nx->prev != NULL) {
                    nx->prev->next = nx;
                } else {
                    p->lists[k].tail = (UiListNode *)nx;
                }
                nx = o->node.next;
            } while (nx != NULL && UiDrawList_ComesBefore((UnkNode_02065fc4_UiDrawList_ComesBefore *)&o->node, (UnkNode_02065fc4_UiDrawList_ComesBefore *)nx));
        } else if (pv != NULL && UiDrawList_ComesBefore((UnkNode_02065fc4_UiDrawList_ComesBefore *)pv, (UnkNode_02065fc4_UiDrawList_ComesBefore *)&o->node)) {
            do {
                pv->next = o->node.next;
                o->node.next = pv;
                if (pv->next != NULL) {
                    pv->next->prev = pv;
                } else {
                    p->lists[k].head = (UiListNode *)pv;
                }
                o->node.prev = pv->prev;
                pv->prev = &o->node;
                if (o->node.prev != NULL) {
                    o->node.prev->next = &o->node;
                } else {
                    p->lists[k].tail = (UiListNode *)&o->node;
                }
                pv = o->node.prev;
            } while (pv != NULL && UiDrawList_ComesBefore((UnkNode_02065fc4_UiDrawList_ComesBefore *)pv, (UnkNode_02065fc4_UiDrawList_ComesBefore *)&o->node));
        }
    } else {
        UiDrawList_Append((u8 *)&p->lists[k], (u8 *)&o->node);
        sHasAppended[k] = 1;
    }
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

static inline s32 Idx(UnkObj_02065e00 *o) { if (o->b6 == 1) return 0; return 1; }
extern "C" void UiDrawLayer_Remove(UiDrawLayer *m, UnkObj_02065e00 *o) {
    s32 idx;
    switch (o->b6) {
    case 1:
        idx = 0;
        break;
    default:
        idx = 1;
        break;
    }
    if (o->node.prev != 0) {
        o->node.prev->next = o->node.next;
    } else {
        m->lists[idx].head = o->node.next;
    }
    if (o->node.next != 0) {
        o->node.next->prev = o->node.prev;
    } else {
        m->lists[idx].tail = o->node.prev;
    }
    o->node.next = 0;
    o->node.prev = 0;
    m->lists[idx].count--;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
struct UnkNode_02065e58_UiDrawLayer_Draw {
    W20Obj *obj;
    UnkNode_02065e58_UiDrawLayer_Draw *next;
    UnkNode_02065e58_UiDrawLayer_Draw *prev;
};

extern "C" void UiDrawLayer_Draw(UiDrawLayer *m, u32 idx) {
    UnkNode_02065e58_UiDrawLayer_Draw *n;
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
                UiDrawList_MergeSort(&m->lists[idx], (UnkNode_02066048 *)m->lists[idx].head, cnt, (UnkNode_02066048 **)&c);
            }
        }
        sHasAppended[idx] = 0;
    }
    UiRenderer_Begin();
    n = (UnkNode_02065e58_UiDrawLayer_Draw *)m->lists[idx].head;
    while (n != 0) {
#ifdef PLATFORM_DC
        dc_ui_object((const struct UiObject *)n->obj);
#endif
        s32 r = n->obj->v13();
        UnkNode_02065e58_UiDrawLayer_Draw *cur = n;
        n = n->next;
        if (sUiDeferSort && r == 0 && !UiObject_IsShownByAnim((s32)cur->obj) && cur->obj->b1) {
            cur->obj->v17();
        }
    }
    UiRenderer_End();
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiDrawLayer_SetDeferredSort(s32 p0) {
    *(u8 *)((u8 *)&sUiDeferSort) = p0;
}

void UiDrawList_Append(u8 *p0, u8 *p1) {
    if (*(u32 *)((u8 *)p0 + 0x4) == 0) {
        *(u32 *)p0 = (u32)p1;
        *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
        *(u32 *)((u8 *)p1 + 0x4) = 0;
        *(u32 *)((u8 *)p1 + 0x8) = 0;
    } else {
        *(u32 *)((u8 *)p1 + 0x4) = 0;
        *(u32 *)((u8 *)p1 + 0x8) = *(u32 *)((u8 *)p0 + 0x4);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x4) + 0x4) = (u32)p1;
        *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
    }
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + 0x1);
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" void UiDrawList_InsertionSort(UiDrawList *l) {
    UnkNode_02065f48 *next;
    BOOL flag;
    UnkNode_02065f48 *cur;
    UnkNode_02065f48 *n;
    UnkNode_02065f48 *p;
    if (l->count < 2) {
        return;
    }
    cur = (UnkNode_02065f48 *)l->head;
    n = cur->next;
    while (n != 0) {
        next = n->next;
        if (UiDrawList_ComesBefore((UnkNode_02065fc4_UiDrawList_ComesBefore *)n, (UnkNode_02065fc4_UiDrawList_ComesBefore *)cur)) {
            cur->next = n->next;
            if (cur->next != 0) {
                cur->next->prev = cur;
            } else {
                l->tail = (UiListNode *)cur;
            }
            p = cur->prev;
            goto check;
            do {
                cur = p;
                p = p->prev;
            check:
                flag = FALSE;
                if (p != 0 && UiDrawList_ComesBefore((UnkNode_02065fc4_UiDrawList_ComesBefore *)n, (UnkNode_02065fc4_UiDrawList_ComesBefore *)p)) {
                    flag = TRUE;
                }
            } while (flag);
            n->prev = cur->prev;
            n->next = cur;
            cur->prev = n;
            if (n->prev != 0) {
                n->prev->next = n;
            } else {
                l->head = (UiListNode *)n;
            }
            if (next != 0) {
                cur = next->prev;
            }
        } else {
            cur = n;
        }
        n = next;
    }
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

struct UnkObj_02065fc4 {
    W20_VTABLE
    u8 pad4[0x50];
    s32 f54;
    u8 pad58[0xd0 - 0x58];
    UnkDef_02065fc4 *fd0;
};

struct UnkNode_02065fc4_UiDrawList_ComesBefore {
    UnkObj_02065fc4 *obj;
};

extern "C" BOOL UiDrawList_ComesBefore(UnkNode_02065fc4_UiDrawList_ComesBefore *a, UnkNode_02065fc4_UiDrawList_ComesBefore *b) {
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

extern "C" UnkNode_02066048 *UiDrawList_MergeSort(UiDrawList *l, UnkNode_02066048 *first, u32 n, UnkNode_02066048 **out) {
    UnkNode_02066048 *mid;
    UnkNode_02066048 *end;
    UnkNode_02066048 *b;
    UnkNode_02066048 *a;
    UnkNode_02066048 *next;
    s32 h1;
    s32 h2;
    if (n == 2) {
        b = first->next;
        if (UiDrawList_ComesBefore((UnkNode_02065fc4_UiDrawList_ComesBefore *)b, (UnkNode_02065fc4_UiDrawList_ComesBefore *)first)) {
            first->next = b->next;
            b->next = first;
            b->prev = first->prev;
            first->prev = b;
            if (first->next != 0) {
                first->next->prev = first;
            }
            if (b->prev != 0) {
                b->prev->next = b;
            }
            if (b->prev == 0) {
                l->head = (UiListNode *)b;
            }
            if (first->next == 0) {
                l->tail = (UiListNode *)first;
            }
            *out = first->next;
            return b;
        }
        *out = b->next;
        return first;
    }
    h1 = n >> 1;
    h2 = n - h1;
    if (h1 > 1) {
        first = UiDrawList_MergeSort(l, first, h1, &mid);
    } else {
        mid = first->next;
    }
    if (h2 > 1) {
        mid = UiDrawList_MergeSort(l, mid, h2, &end);
    } else {
        end = mid->next;
    }
    b = mid;
    a = first;
    for (;;) {
        if (UiDrawList_ComesBefore((UnkNode_02065fc4_UiDrawList_ComesBefore *)b, (UnkNode_02065fc4_UiDrawList_ComesBefore *)a)) {
            next = b->next;
            b->prev->next = next;
            if (next != 0) {
                next->prev = b->prev;
            } else {
                l->tail = (UiListNode *)b->prev;
            }
            b->prev = a->prev;
            b->next = a;
            a->prev = b;
            if (b->prev != 0) {
                b->prev->next = b;
            } else {
                l->head = (UiListNode *)b;
            }
            if (a->next == 0) {
                l->tail = (UiListNode *)a;
            }
            if (a == first) {
                first = b;
            }
            b = next;
            if (next == end) {
                break;
            }
        } else {
            a = a->next;
            if (a == b) {
                break;
            }
        }
    }
    *out = end;
    return first;
}

#pragma thumb reset
#pragma optimize_for_size reset

