#include <nitro/types.h>
#include "game/Network/NetHeap.h"
#include "engine/Memory/Heap.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSystem/fnd/expheap.h"

#pragma thumb on

s32 NetHeap_ctor(u8 *p0, s32 p1) {
    Heap_Push(0);
    s32 t0 = (s32)Heap_Alloc(3, p1);
    *(u32 *)p0 = t0;
    s32 t1 = (s32)NNS_FndCreateExpHeapEx((void *)t0, p1, 0);
    *(u32 *)((u8 *)p0 + 0x4) = t1;
    Heap_Pop();
    return (s32)p0;
}

s32 NetHeap_Alloc(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = OS_DisableInterrupts();
    ((s32 (*)())NNS_FndSetGroupIDForExpHeap)(*(u32 *)((u8 *)p0 + 0x4), p2);
    s32 t1 = (s32)NNS_FndAllocFromExpHeapEx((void *)*(u32 *)((u8 *)p0 + 0x4), p1, 4);
    OS_RestoreInterrupts(t0);
    return t1;
}

void *NetHeap_AllocAligned(NetHeap *heap, u32 size, s32 align, s32 tag)
{
    u32 s = OS_DisableInterrupts();
    void *p;
    ((void (*)(void *, s32))NNS_FndSetGroupIDForExpHeap)(heap->expHeap, tag);
    p = NNS_FndAllocFromExpHeapEx(heap->expHeap, size, align);
    OS_RestoreInterrupts(s);
    return p;
}

void NetHeap_Free(u8 *p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    NNS_FndFreeToExpHeap((void *)*(u32 *)((u8 *)p0 + 0x4), (void *)p1);
    OS_RestoreInterrupts(t0);
}

s32 NetPacketHeap_ctor(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    s32 t0 = NetHeap_Alloc((u8 *)p1, p2, 0x49);
    *(u32 *)((u8 *)p0 + 0x4) = t0;
    s32 t1 = (s32)NNS_FndCreateExpHeapEx((void *)t0, p2, 0);
    *(u32 *)((u8 *)p0 + 0x8) = t1;
    return (s32)p0;
}

s32 NetPacketHeap_dtor(u8 *p0) {
    ((s32 (*)())NNS_FndDestroyExpHeap)(*(u32 *)((u8 *)p0 + 0x8));
    NetHeap_Free((u8 *)(*(u32 *)p0), *(u32 *)((u8 *)p0 + 0x4));
    return (s32)p0;
}

s32 NetPacketHeap_Alloc(u8 *p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    *(u32 *)((u8 *)p0 + 0xc) = (*(u32 *)((u8 *)p0 + 0xc) + 0x1);
    s32 t1 = (s32)NNS_FndAllocFromExpHeapEx((void *)*(u32 *)((u8 *)p0 + 0x8), p1, 0x20);
    OS_RestoreInterrupts(t0);
    return t1;
}

void NetPacketHeap_Free(u8 *p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    *(u32 *)((u8 *)p0 + 0x10) = (*(u32 *)((u8 *)p0 + 0x10) + 0x1);
    NNS_FndFreeToExpHeap((void *)*(u32 *)((u8 *)p0 + 0x8), (void *)p1);
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset

