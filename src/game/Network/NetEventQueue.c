#include <nitro/types.h>
#include "game/Network/NetEventQueue.h"
#include "game/Network/NetHeap.h"
#include "libs/NitroSDK/os/os_system.h"

#pragma thumb on

void NetEventQueue_SetHeap(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x8) = p1;
}

s32 NetEventQueue_New(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = NetHeap_Alloc((u8 *)*(u32 *)((u8 *)p0 + 0x8), (s32)((u8 *)p2 + 0xc), ((u32)((s32)p1 << 0x10) >> 0x10));
    *(u32 *)((u8 *)t0 + 0x8) = p1;
    return t0;
}

void NetEventQueue_PushSimple(u8 *p0, s32 p1) {
    s32 t0 = NetHeap_Alloc((u8 *)*(u32 *)((u8 *)p0 + 0x8), 0xc, ((u32)((s32)p1 << 0x10) >> 0x10));
    *(u32 *)((u8 *)t0 + 0x8) = p1;
    s32 t1 = OS_DisableInterrupts();
    s32 v2 = *(u32 *)((u8 *)p0 + 0x4);
    if (*(u32 *)((u8 *)p0 + 0x4) == 0) {
        *(u32 *)p0 = t0;
        *(u32 *)((u8 *)p0 + 0x4) = t0;
        *(u32 *)t0 = 0;
        *(u32 *)((u8 *)t0 + 0x4) = 0;
        v2 = 0;
    } else {
        *(u32 *)t0 = 0;
        *(u32 *)((u8 *)t0 + 0x4) = *(u32 *)((u8 *)p0 + 0x4);
        s32 t3 = *(u32 *)((u8 *)p0 + 0x4);
        *(u32 *)t3 = t0;
        *(u32 *)((u8 *)p0 + 0x4) = t0;
        v2 = t3;
    }
    ((s32 (*)())OS_RestoreInterrupts)(t1, v2);
}

void NetEventQueue_Push(u8 *p0, u8 *p1) {
    s32 t0 = OS_DisableInterrupts();
    s32 v1 = *(u32 *)((u8 *)p0 + 0x4);
    if (*(u32 *)((u8 *)p0 + 0x4) == 0) {
        *(u32 *)p0 = (u32)p1;
        *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
        *(u32 *)p1 = 0;
        *(u32 *)((u8 *)p1 + 0x4) = 0;
        v1 = 0;
    } else {
        *(u32 *)p1 = 0;
        *(u32 *)((u8 *)p1 + 0x4) = *(u32 *)((u8 *)p0 + 0x4);
        s32 t2 = *(u32 *)((u8 *)p0 + 0x4);
        *(u32 *)t2 = (u32)p1;
        *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
        v1 = t2;
    }
    ((s32 (*)())OS_RestoreInterrupts)(t0, v1);
}

s32 NetEventQueue_Peek(u8 *p0) {
    s32 enabled = OS_DisableInterrupts();
    s32 t0 = *(u32 *)p0;
    OS_RestoreInterrupts(enabled);
    return t0;
}

void NetEventQueue_Remove(u8 *p0, u8 *p1) {
    s32 t0 = OS_DisableInterrupts();
    u32 t1 = *(u32 *)((u8 *)p1 + 0x4);
    u32 t2 = *(u32 *)p1;
    if (t1 != 0) {
        *(u32 *)t1 = t2;
    } else {
        *(u32 *)p0 = t2;
    }
    u32 t3 = *(u32 *)p1;
    u32 t4 = *(u32 *)((u8 *)p1 + 0x4);
    if (t3 != 0) {
        *(u32 *)((u8 *)t3 + 0x4) = t4;
    } else {
        *(u32 *)((u8 *)p0 + 0x4) = t4;
    }
    *(u32 *)p1 = 0;
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    u32 t5 = *(u32 *)((u8 *)p0 + 0x8);
    NetHeap_Free((u8 *)t5, (s32)p1);
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset

