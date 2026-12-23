#include <nitro/types.h>
#include "libs/DWC/util/util_list.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/NitroSDK/os/os_interrupt.h"

#pragma thumb on

void DWCUtilList_Create(void) {
    s32 t0 = ((s32 (*)())DWCUtilHeap_Alloc)(0x10, 4);
    *(u32 *)t0 = 0;
    *(u32 *)((u8 *)t0 + 0x4) = (t0 + 0x8);
    *(u32 *)((u8 *)t0 + 0x8) = t0;
    *(u32 *)((u8 *)t0 + 0xc) = 0;
}

void DWCUtilList_Destroy(void *p) {
    DWCUtilHeap_FreeAndClear((u8 *)&p);
}

void DWCUtilList_Remove(u8 *p0) {
    s32 t0 = OS_DisableIrqMask(1);
    *(u32 *)((u8 *)*(u32 *)p0 + 0x4) = *(u32 *)((u8 *)p0 + 0x4);
    s32 t1 = *(u32 *)p0;
    *(u32 *)*(u32 *)((u8 *)p0 + 0x4) = t1;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)p0 = 0;
    ((s32 (*)())OS_EnableIrqMask)(t0, 0, t1);
}

void DWCUtilList_InsertBefore(u8 *p0, u8 *p1) {
    s32 t0 = OS_DisableIrqMask(1);
    *(u32 *)((u8 *)*(u32 *)p0 + 0x4) = (u32)p1;
    s32 t1 = *(u32 *)p0;
    *(u32 *)p1 = t1;
    *(u32 *)((u8 *)p1 + 0x4) = (u32)p0;
    *(u32 *)p0 = (u32)p1;
    ((s32 (*)())OS_EnableIrqMask)(t0, t1);
}

void DWCUtilList_Append(s32 p0) {
    ((s32 (*)())DWCUtilList_InsertBefore)(((u8 *)p0 + 0x8));
}

void DWCUtilList_Prepend(u8 *p0) {
    ((s32 (*)())DWCUtilList_InsertBefore)(*(u32 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset

