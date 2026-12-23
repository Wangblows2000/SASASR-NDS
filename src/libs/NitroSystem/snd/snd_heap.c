#include <nitro/types.h>
#include "libs/NitroSystem/snd/snd_heap.h"
#include "libs/NitroSDK/snd/snd_command.h"
#include "libs/NitroSystem/fnd/frameheap.h"
#include "libs/NitroSystem/fnd/list.h"

typedef struct UnkBlock_020c78dc UnkBlock_020c78dc;
typedef struct UnkBlock_020c794c UnkBlock_020c794c;

struct UnkBlock_020c794c {
    u8 link[8];
    u32 size;
    void (*cb)(void *p, u32 size, u32 a, u32 b);
    u32 arg0;
    u32 arg1;
    u8 pad18[8];
    u8 body[4];
};

struct UnkBlock_020c78dc {
    u8 link[8];
    u32 arg0;
    void (*cb)(void *p, u32 a, u32 b, u32 c);
    u32 arg1;
    u32 arg2;
    u8 pad18[8];
    u8 body[4];
};

#pragma thumb on

s32 NNS_SndHeapCreate(s32 p0, s32 p1) {
    if ((u32)((s32)((u8 *)p0 + 0x3) & ~3) > (u32)((s32)p0 + (s32)p1)) {
        return 0;
    }
    if ((u32)(((s32)p0 + (s32)p1) - ((s32)((u8 *)p0 + 0x3) & ~3)) < (u32)0x10) {
        return 0;
    }
    s32 t0 = (s32)NNS_FndCreateFrmHeapEx((void *)(((s32)((u8 *)p0 + 0x3) & ~3) + 0x10), ((((s32)p0 + (s32)p1) - ((s32)((u8 *)p0 + 0x3) & ~3)) - 0x10), 0);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = InitHeap((u8 *)((s32)((u8 *)p0 + 0x3) & ~3), t0);
    if (t1 == 0) {
        ((s32 (*)())NNS_FndDestroyFrmHeap)(t0);
        return 0;
    }
    return ((s32)((u8 *)p0 + 0x3) & ~3);
}

void NNS_SndHeapDestroy(u8 *p0) {
    ((s32 (*)())NNS_SndHeapClear)();
    ((s32 (*)())NNS_FndDestroyFrmHeap)(*(u32 *)p0);
}

void NNS_SndHeapClear(NNSSndHeap *h) {
    void *grp;
    UnkBlock_020c78dc *b;
    BOOL called = FALSE;
    for (grp = (void *)NNS_FndGetPrevListObject(((u8 *)&h->sectionList), (s32)NULL); grp != NULL; grp = (void *)NNS_FndGetPrevListObject(((u8 *)&h->sectionList), (s32)NULL)) {
        b = NULL;
        while ((b = (UnkBlock_020c78dc *)NNS_FndGetPrevListObject(grp, (s32)b)) != NULL) {
            if (b->cb != NULL) {
                b->cb(b->body, b->arg0, b->arg1, b->arg2);
                called = TRUE;
            }
        }
        NNS_FndRemoveListObject((W42List *)((u8 *)&h->sectionList), grp);
    }
    NNS_FndFreeToFrmHeap((s32)h->handle, 3);
    if (called) {
        EraseSync();
    }
    NewSection((u8 *)h);
}

void *NNS_SndHeapAlloc(NNSSndHeap *h, u32 size, void (*cb)(void *, u32, u32, u32), u32 arg0, u32 arg1) {
    UnkBlock_020c794c *b = (UnkBlock_020c794c *)NNS_FndAllocFromFrmHeapEx(h->handle, ((size + 0x1f) & ~0x1f) + 0x20, 0x20);
    void *grp;
    if (b == NULL) {
        return NULL;
    }
    grp = (void *)NNS_FndGetPrevListObject(((u8 *)&h->sectionList), (s32)NULL);
    b->size = size;
    b->cb = cb;
    b->arg0 = arg0;
    b->arg1 = arg1;
    NNS_FndAppendListObject(grp, (u8 *)b);
    return b->body;
}

void InitHeapSection(s32 p0) {
    NNS_FndInitList((u8 *)p0, 0);
}

s32 InitHeap(u8 *p0, s32 p1) {
    NNS_FndInitList(((u8 *)p0 + 0x4), 0xc);
    *(u32 *)p0 = p1;
    s32 t0 = NewSection(p0);
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

s32 NewSection(u8 *p0) {
    s32 t0 = (s32)NNS_FndAllocFromFrmHeapEx((void *)(*(u32 *)p0), 0x14, 4);
    if (t0 == 0) {
        return 0;
    }
    InitHeapSection(t0);
    NNS_FndAppendListObject((NNSFndList *)((u8 *)p0 + 0x4), (u8 *)t0);
    return 1;
}

void EraseSync(void) {
    s32 t0 = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(t0);
}

#pragma thumb reset

