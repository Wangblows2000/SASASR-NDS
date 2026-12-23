// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiDrawLayer.h"
#include "engine/Graphics/Ui/UiGroup.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "libs/Runtime/fp/f_itof.h"

typedef struct UnkList_02118c0c UnkList_02118c0c;
typedef struct UnkSub_02063b9c UnkSub_02063b9c;

struct UnkList_02118c0c {
    u32 f0;
    W20Node *head;
    W20Node *tail;
};

struct UnkSub_02063b9c {
    u8 pad0[0x24];
    s32 f24;
    s32 f28;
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
extern "C" void UiObject_Reset(W20Obj *p) {
    p->fc8 = 0;
    p->b3 = 0;
    p->f68 = 0;
    p->v50();
    p->fcf = 0;
    p->b4 = 1;
    p->v16();
    p->v21();
    p->v46(p->ff8);
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" void UiObject_AddToUpdateList(W20Obj *p) {
    if (!p->b2 && !p->b5) {
        if ((*(UnkList_02118c0c *)&gUiSceneManager).tail == 0) {
            (*(UnkList_02118c0c *)&gUiSceneManager).head = &p->node;
            (*(UnkList_02118c0c *)&gUiSceneManager).tail = &p->node;
            p->node.next = 0;
            p->node.prev = 0;
        } else {
            p->node.next = 0;
            p->node.prev = (*(UnkList_02118c0c *)&gUiSceneManager).tail;
            (*(UnkList_02118c0c *)&gUiSceneManager).tail->next = &p->node;
            (*(UnkList_02118c0c *)&gUiSceneManager).tail = &p->node;
        }
        p->b2 = 1;
    }
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiObject_RemoveFromUpdateList(u8 *p0) {
    if (((u32)(*(u8 *)((u8 *)p0 + 0xce) << 0x1d) >> 0x1f) == 1) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x2c);
        if (t0 != 0) {
            *(u32 *)((u8 *)t0 + 0x4) = *(u32 *)((u8 *)p0 + 0x28);
        } else {
            *(u32 *)((u8 *)((u8 *)&gUiSceneManager) + 0x4) = *(u32 *)((u8 *)p0 + 0x28);
        }
        s32 t1 = *(u32 *)((u8 *)p0 + 0x28);
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x8) = *(u32 *)((u8 *)p0 + 0x2c);
        } else {
            *(u32 *)((u8 *)((u8 *)&gUiSceneManager) + 0x8) = *(u32 *)((u8 *)p0 + 0x2c);
        }
        *(u32 *)((u8 *)p0 + 0x28) = 0;
        *(u32 *)((u8 *)p0 + 0x2c) = 0;
        *(u8 *)((u8 *)p0 + 0xce) = (*(u8 *)((u8 *)p0 + 0xce) & ~4);
    }
}

s32 UiObject_AddToDrawList(s32 p0) {
    s32 t0 = *(u8 *)((u8 *)p0 + 0xce);
    s32 v1 = t0;
    if (((u32)(*(u8 *)((u8 *)p0 + 0xce) << 0x1e) >> 0x1f) == 0) {
        s32 v2 = ((u32)(v1 << 0x1a) >> 0x1f);
        if (((u32)(v1 << 0x1a) >> 0x1f) == 0) {
            UiDrawLayer_Add((UiDrawLayer *)*(u32 *)((u8 *)p0 + 0xec), (UnkObj_02065d04 *)p0);
            s32 t3 = (2 | *(u8 *)((u8 *)p0 + 0xce));
            *(u8 *)((u8 *)p0 + 0xce) = t3;
            v2 = t3;
        }
        v1 = v2;
    }
    return v1;
}

void UiObject_RemoveFromDrawList(s32 p0) {
    if (((u32)(*(u8 *)((u8 *)p0 + 0xce) << 0x1e) >> 0x1f) == 1) {
        UiDrawLayer_Remove((UiDrawLayer *)*(u32 *)((u8 *)p0 + 0xec), (UnkObj_02065e00 *)p0);
        *(u8 *)((u8 *)p0 + 0xce) = (*(u8 *)((u8 *)p0 + 0xce) & ~2);
    }
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" BOOL UiObject_SampleAnimAtLabel(W20Obj *p, s32 a, s32 b) {
    UiKeyframe *r = ((UiKeyframe * (*)(void *, s32))UiKeyframeTrack_FindKeyframe)(p->fd4, b);
    if (r == 0) {
        return FALSE;
    }
    ((void (*)(void *, s32, s32, u32, u8))UiKeyframeTrack_Evaluate)(p->fd4, a, r->frame, p->f58, p->fcf);
    p->fcc = p->f4e;
    p->v45();
    return TRUE;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" BOOL UiObject_SampleAnimAtFrame(W20Obj *p, s32 a, s32 b) {
    ((void (*)(void *, s32, s32, u32, u8))UiKeyframeTrack_Evaluate)(p->fd4, a, b, p->f58, p->fcf);
    p->fcc = p->f4e;
    p->v45();
    return TRUE;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" void UiObject_ApplyAnimFrame(W20Obj *p) {
    ((void (*)(void *, void *, s32, u32, u8))UiKeyframeTrack_Evaluate)(p->fd4, p->f30, p->f68, p->f58, p->fcf);
    p->fcc = p->f4e;
    p->v45();
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
extern "C" void UiObject_SetAnimOverrides(W20Obj *p, u8 a) {
    if (a == 0) {
        p->fcf = 0;
    } else {
        p->fcf |= a;
    }
    p->v50();
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
extern "C" void UiObject_Show(W20Obj *p, s32 a) {
    if (a != 0) {
        if (p->fd8 != 0) {
            if (p->fd8->b0) {
                p->b0 = 1;
            }
        } else {
            p->b0 = 1;
        }
    } else {
        p->b0 = 1;
    }
    if (p->b0 == 1) {
        p->v16();
    }
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiObject_ShowAll(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x48))(p0, 0);
}

void UiObject_Hide(u8 *p0) {
    s32 t0 = (*(u8 *)((u8 *)p0 + 0xce) & ~1);
    *(u8 *)((u8 *)p0 + 0xce) = t0;
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x3c))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x3c), t0);
}

void UiObject_HideAll(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x4c))(p0, 0);
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
extern "C" u8 *UiObject_EditTransform(W20Obj *p) {
    p->b4 = 1;
    p->v16();
    return p->f30;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiObject_IsShownByAnim(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t0 != 0) {
        if (*(u16 *)((u8 *)p0 + 0xcc) == 0) {
            return 0;
        }
        s32 t1 = ((s32 (*)(...))UiGroup_IsShownByAnim)(t0, t0);
        return t1;
    }
    if (*(u16 *)((u8 *)p0 + 0xcc) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
extern "C" void UiObject_Enable(W20Obj *p) {
    p->b5 = 0;
    p->v16();
    p->v20();
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on
extern "C" void UiObject_Disable(W20Obj *p) {
    p->v17();
    p->v21();
    p->b5 = 1;
}

#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#pragma thumb on

extern "C" void UiObject_GetPosition(W20Obj *p, s32 *out) {
    if (p->fd8 != 0) {
        UnkSub_02063b9c *s = (UnkSub_02063b9c *)((u8 *)p->fd8 + 0x124);
        out[0] = s->f24 + p->f3c;
        out[1] = s->f28 + p->f40;
    } else {
        out[0] = p->f3c;
        out[1] = p->f40;
    }
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiObject_GetDepth(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)(...))*(u32 *)(*(u32 *)t0 + 0x90))(t0, *(u32 *)(*(u32 *)t0 + 0x90));
        s32 t2 = ((s32 (*)(...))_fflt)(*(u32 *)((u8 *)p0 + 0x54));
        _fadd(t2, t1);
        return;
    }
    ((s32 (*)(...))_fflt)(*(u32 *)((u8 *)p0 + 0x54));
}

void UiObject_GetBounds(s32 p0, u8 *p1) {
    *(u32 *)p1 = -1;
    *(u32 *)((u8 *)p1 + 0x4) = -1;
    *(u32 *)((u8 *)p1 + 0x8) = -1;
    *(u32 *)((u8 *)p1 + 0xc) = -1;
    *(u32 *)((u8 *)p1 + 0x10) = -1;
    *(u32 *)((u8 *)p1 + 0x14) = -1;
    *(u32 *)((u8 *)p1 + 0x18) = -1;
    *(u32 *)((u8 *)p1 + 0x1c) = -1;
    *(u8 *)((u8 *)p1 + 0x20) = 0;
}

#pragma thumb reset

