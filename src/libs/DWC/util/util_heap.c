#include <nitro/types.h>
#include "libs/DWC/util/util_heap.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSystem/fnd/expheap.h"

#pragma thumb on

void DWCUtilHeap_Init(s32 p0) {
    MI_CpuFill8((void *)p0, 0, 0x40000);
    s32 t0 = (s32)NNS_FndCreateExpHeapEx((void *)p0, 0x40000, 0);
    *(u32 *)((u8 *)&sHeap_util_heap) = t0;
    if (t0 == 0) {
        ((s32 (*)())OS_Terminate)(t0, ((u8 *)&sHeap_util_heap));
    }
}

void DWCUtilHeap_Shutdown(void) {
    ((s32 (*)())NNS_FndDestroyExpHeap)(*(u32 *)((u8 *)&sHeap_util_heap));
    *(u32 *)((u8 *)&sHeap_util_heap) = 0;
}

s32 DWCUtilHeap_AllocRaw(s32 p0, s32 p1) {
    s32 t0 = OS_DisableIrqMask(1);
    s32 t1 = (s32)NNS_FndAllocFromExpHeapEx((void *)*(u32 *)((u8 *)&sHeap_util_heap), p0, p1);
    if (t1 == 0) {
        OS_Terminate();
    }
    OS_EnableIrqMask(t0);
    return t1;
}

s32 DWCUtilHeap_Alloc(s32 p0) {
    s32 t0 = ((s32 (*)())DWCUtilHeap_AllocRaw)();
    MI_CpuFill8((void *)t0, 0, p0);
    return t0;
}

void DWCUtilHeap_FreeAndClear(u8 *p0) {
    s32 t0 = OS_DisableIrqMask(1);
    s32 t1 = *(u32 *)p0;
    if (t1 != 0) {
        NNS_FndFreeToExpHeap((void *)*(u32 *)((u8 *)&sHeap_util_heap), (void *)t1);
        OS_EnableIrqMask(t0);
        *(u32 *)p0 = 0;
    }
}

void DWCUtilHeap_Free(s32 p0) {
    s32 t0 = OS_DisableIrqMask(1);
    if ((s32)p0 != 0) {
        NNS_FndFreeToExpHeap((void *)*(u32 *)((u8 *)&sHeap_util_heap), (void *)p0);
        OS_EnableIrqMask(t0);
    }
}

#pragma thumb reset

