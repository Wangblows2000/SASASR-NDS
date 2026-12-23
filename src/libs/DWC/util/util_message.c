#include <nitro/types.h>
#include "libs/DWC/util/util_message.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_stack.h"

typedef struct UnkStruct_021202ac UnkStruct_021202ac;

struct UnkStruct_021202ac {
    u8 pad[0x60];
    void *f60;
};

#pragma thumb on

void DWCUtilMessage_Init(void) {
    s32 t0 = ((s32 (*)())DWCUtilHeap_Alloc)(0x64, 4);
    *(u32 *)sPool_util_message = t0;
    s32 t1 = (s32)DWCUtilStack_CreateFilled(8, t0, 0xc);
    *(u32 *)((u8 *)*(u32 *)sPool_util_message + 0x60) = t1;
}

void DWCUtilMessage_Shutdown(void) {
    DWCUtilHeap_FreeAndClear(sPool_util_message);
}

DWCUtilMessages *DWCUtilMessage_Load(void *src) {
    u32 size;
    DWCUtilMessages *obj = (DWCUtilMessages *)DWCUtilStack_Pop((*(UnkStruct_021202ac * *)sPool_util_message)->f60);
    u8 *h = DWCUtilFile_Load(src, &size, 4);
    u8 *b;
    obj->file = h;
    b = h + 0x20;
    obj->entries = (const u32 *)(b + 0x10);
    obj->texts = b + *(u32 *)(b + 4) + 8;
    return obj;
}

void DWCUtilMessage_Unload(u8 *p0) {
    ((s32 (*)())DWCUtilFile_Unload)(*(u32 *)((u8 *)p0 + 0x8));
    DWCUtilStack_Push((u8 *)*(u32 *)((u8 *)*(u32 *)sPool_util_message + 0x60), (s32)p0);
}

s32 DWCUtil_GetMessage(u8 *p0, s32 p1) {
    return (*(u32 *)((u8 *)p0 + 0x4) + *(u32 *)((u8 *)*(u32 *)p0 + ((u32)((s32)p1 << 0x10) >> 0xe)));
}

s32 DWCUtil_GetMessageWithDigit(u8 *p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x4) + *(u32 *)((u8 *)*(u32 *)p0 + ((u32)((s32)p1 << 0x10) >> 0xe)));
    if ((s32)p2 >= 0) {
        *(u16 *)((u8 *)t0 + ((s32)p2 << 1)) = (u32)((u8 *)p3 + 0x30);
    }
    return t0;
}

#pragma thumb reset

