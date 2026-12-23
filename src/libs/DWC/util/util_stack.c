#include <nitro/types.h>
#include "libs/DWC/util/util_stack.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

#pragma thumb on

void DWCUtilStack_Create(s32 p0) {
    s32 t0 = ((s32 (*)())DWCUtilHeap_Alloc)((((s32)((u8 *)p0 + 0x1) << 2) + 0x8), 4);
    *(u16 *)t0 = (u32)((u8 *)p0 + 0x1);
    *(u8 *)((u8 *)t0 + 0x2) = 0;
    *(u8 *)((u8 *)t0 + 0x3) = 0;
}

DWCUtilStack *DWCUtilStack_CreateFilled(s32 n, u32 start, u32 step) {
    DWCUtilStack *q = ((DWCUtilStack * (*)(s32, u32, u32))DWCUtilStack_Create)(n, start, step);
    s32 i;
    for (i = 0; i < n; i++) {
        ((u32 *)&q->items)[i] = start;
        start += step;
    }
    q->top = n;
    return q;
}

void DWCUtilStack_Destroy(void *p) {
    DWCUtilHeap_FreeAndClear((u8 *)&p);
}

void DWCUtilStack_Push(u8 *p0, s32 p1) {
    s32 t0 = OS_DisableIrqMask(1);
    s32 t1 = FX_ModS32((*(u8 *)((u8 *)p0 + 0x3) + 0x1), *(u16 *)p0);
    s32 t2 = *(u8 *)((u8 *)p0 + 0x2);
    if (t1 == t2) {
        ((s32 (*)())OS_Terminate)(t2);
    }
    *(u32 *)((u8 *)((s32)p0 + (*(u8 *)((u8 *)p0 + 0x3) << 2)) + 0x4) = p1;
    *(u8 *)((u8 *)p0 + 0x3) = t1;
    OS_EnableIrqMask(t0);
}

u32 DWCUtilStack_Pop(DWCUtilStack *q) {
    u32 ret = 0;
    s32 saved = OS_DisableIrqMask(1);
    if (q->bottom != q->top) {
        q->top = FX_ModS32(q->top + q->size - 1, q->size);
        ret = ((u32 *)&q->items)[*(volatile u8 *)&q->top];
    }
    OS_EnableIrqMask(saved);
    return ret;
}

#pragma thumb reset

