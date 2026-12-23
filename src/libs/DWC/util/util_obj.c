#include <nitro/types.h>
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_list.h"
#include "libs/DWC/util/util_stack.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSystem/g2d/types.h"

/* block allocator pair at sAllocators_util_obj (2 x 0x228) */

#pragma thumb on

#define EX(i) (*(DWCUtilObjAllocator *)((u8 *)sAllocators_util_obj + (i) * sizeof(DWCUtilObjAllocator)))

void DWCUtilObj_Create(s32 idx, u32 n, BOOL fromHead) {
    DWCUtilObj *node;
    DWCUtilObj *p;
    DWCUtilObj *q;
    u32 addr;
    s32 irq;

    node = (DWCUtilObj *)DWCUtilStack_Pop(EX(idx).freeNodes);
    irq = OS_DisableIrqMask(1);
    if (fromHead) {
        for (p = &EX(idx).first; p != &EX(idx).last; p = q) {
            q = p->next;
            addr = (u32)p->oam + p->count * 8;
            if (addr + n * 8 <= (u32)q->oam) {
                (*(u32 *)&node->oam) = addr;
                DWCUtilList_InsertBefore((u8 *)q, (u8 *)node);
                break;
            }
        }
        if (p == &EX(idx).last) {
            OS_Terminate();
        }
    } else {
        for (p = &EX(idx).last; p != &EX(idx).first; p = q) {
            q = p->prev;
            addr = (u32)p->oam - n * 8;
            if (addr >= (u32)q->oam + q->count * 8) {
                (*(u32 *)&node->oam) = addr;
                DWCUtilList_InsertBefore((u8 *)p, (u8 *)node);
                break;
            }
        }
        if (p == &EX(idx).first) {
            OS_Terminate();
        }
    }
    OS_EnableIrqMask(irq);
    node->count = n;
}

void DWCUtilObj_Destroy(DWCUtilObj *o) {
    u32 *e = (u32 *)o->oam;
    s32 idx = 0;
    s32 i;
    for (i = 0; i < o->count; i++) {
        *e = (*e & 0xc1fffcff) | 0x200;
        e += 2;
    }
    DWCUtilList_Remove((u8 *)o);
    if ((u8 *)o >= (u8 *)&sAllocators_util_obj[1]) {
        idx = 1;
    }
    DWCUtilStack_Push((u8 *)(u32)sAllocators_util_obj[idx].freeNodes, (s32)o);
}

s32 DWCUtilObj_GetOam(u8 *p0, s32 p1) {
    return (*(u32 *)((u8 *)p0 + 0x8) + ((s32)p1 << 3));
}

s32 DWCUtilObj_GetOamCount(u8 *p0) {
    return *(u8 *)((u8 *)p0 + 0xc);
}

void DWCUtilObj_SetEffect(DWCUtilObj *o, s32 idx, u32 mode, u32 aff) {
    GXOamAttr *oam = o->oam;
    s32 i;
    if (idx >= 0) {
        if (mode != 0x100 && mode != 0x300) {
            oam[idx].attr01 = (oam[idx].attr01 & 0xc1fffcff) | mode;
        } else {
            oam[idx].attr01 = mode | (oam[idx].attr01 & 0xc1fffcff) | (aff << 25);
        }
        return;
    }
    for (i = 0; i < o->count; i++) {
        if (mode != 0x100 && mode != 0x300) {
            oam[i].attr01 = (oam[i].attr01 & 0xc1fffcff) | mode;
        } else {
            oam[i].attr01 = (oam[i].attr01 & 0xc1fffcff) | mode | (aff << 25);
        }
    }
}

static inline void SetModePal_0208c8d8(GXOamAttr *p, u32 mode, u32 pal) {
    p->attr01 = (p->attr01 & 0xfffff3ff) | (mode << 10);
    p->attr2 = (p->attr2 & 0xffff0fff) | (pal << 12);
}

void DWCUtilObj_SetModeAndPalette(DWCUtilObj *o, s32 idx, u32 mode, u32 pal) {
    GXOamAttr *oam = o->oam;
    s32 i;
    if (idx >= 0) {
        SetModePal_0208c8d8(&oam[idx], mode, pal);
        return;
    }
    for (i = 0; i < o->count; i++) {
        SetModePal_0208c8d8(&oam[i], mode, pal);
    }
}

static inline void GetPos_0208c940(const GXOamAttr *oam, u32 *x, u32 *y) {
    *x = (oam->attr01 & 0x01ff0000) >> 16;
    *y = oam->attr01 & 0xff;
}

static inline void SetPos_0208c940(GXOamAttr *oam, s32 x, s32 y) {
    oam->attr01 = (oam->attr01 & 0xfe00ff00) | (u8)y | (((u32)x << 23) >> 7);
}

void DWCUtilObj_SetPosition(DWCUtilObj *o, s32 idx, s32 x, s32 y) {
    GXOamAttr *oam = o->oam;
    s32 i;
    int x0;
    int y0;
    s32 dx;
    s32 dy;
    int xi;
    int yi;
    if (idx >= 0) {
        SetPos_0208c940(&oam[idx], x, y);
        return;
    }
    GetPos_0208c940(&oam[0], (u32 *)&x0, (u32 *)&y0);
    SetPos_0208c940(&oam[0], x, y);
    dx = x - x0;
    dy = y - y0;
    for (i = 1; i < o->count; i++) {
        GetPos_0208c940(&oam[i], (u32 *)&xi, (u32 *)&yi);
        SetPos_0208c940(&oam[i], xi + dx, yi + dy);
    }
}

static inline void SetPrio(GXOamAttr *p, u32 prio) {
    p->attr2 = (p->attr2 & 0xfffff3ff) | (prio << 10);
}

void DWCUtilObj_SetPriority(DWCUtilObj *o, s32 idx, u32 prio) {
    GXOamAttr *oam = o->oam;
    s32 i;
    if (idx >= 0) {
        SetPrio(&oam[idx], prio);
        return;
    }
    for (i = 0; i < o->count; i++) {
        SetPrio(&oam[i], prio);
    }
}

void DWCUtilObj_GetPosition(u8 *p0, s32 p1, u8 *p2, u8 *p3) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)p2 = ((u32)(0x1ff0000 & *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + ((s32)p1 << 3))) >> 0x10);
    *(u32 *)p3 = ((u32)(*(u32 *)((u8 *)t0 + ((s32)p1 << 3)) << 0x18) >> 0x18);
}

#pragma thumb reset

