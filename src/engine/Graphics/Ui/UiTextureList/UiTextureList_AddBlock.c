// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 key;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u16 f8;
    u16 fa;
    void *fc;
    u32 f10;
    u32 f14;
    u32 f18;
    void *f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
} UnkEntry_020672ec;

typedef struct {
    u32 key;
    s32 ref;
    UnkEntry_020672ec *f8;
} UnkCache_020672ec;

typedef struct {
    u32 f0;
    s32 count;
} UnkCacheHdr_020672ec;

typedef struct UnkNode_020672ec {
    struct UnkNode_020672ec *next;
    struct UnkNode_020672ec *prev;
    u32 count;
    UnkEntry_020672ec entries[1];
} UnkNode_020672ec;

typedef struct {
    UnkNode_020672ec *head;
    UnkNode_020672ec *tail;
} UnkList_020672ec;

extern UnkCacheHdr_020672ec sUiVramQueue;
extern UnkCache_020672ec sUiVramQueue_sharedTextures[];
extern u32 (*NNS_GfdDefaultFuncAllocPlttVram)(u32 size, BOOL a, BOOL b);
extern u32 (*NNS_GfdDefaultFuncAllocTexVram)(u32 size, BOOL a, BOOL b);
extern "C" void DC_FlushRange(void *p, u32 size);
extern "C" void UiVramQueue_AddPalette(void *src, u32 addr, u32 size, u32 key, BOOL f);
extern "C" void UiVramQueue_AddTexture(void *src, u32 addr, u32 size, u32 key, BOOL f);

#pragma thumb on
#pragma always_inline on
static inline void Load_020672ec(UnkEntry_020672ec *e) {
    if (e->f5 == 0 && (e->f4 == 1 || e->f4 == 6)) {
        *(u16 *)e->fc = 0;
        DC_FlushRange(e->fc, e->f10);
    }
    if (e->f10 != 0) {
        u32 k;
        u32 addr;
        k = e->f14 = NNS_GfdDefaultFuncAllocPlttVram(e->f10, FALSE, FALSE);
        addr = (k & 0xffff) << 3;
        UiVramQueue_AddPalette(e->fc, addr, ((k & 0xffff0000) >> 16) << 3, k, FALSE);
        e->f28 = addr;
    }
    if (e->f20 != 0) {
        u32 k;
        u32 addr;
        k = e->f18 = NNS_GfdDefaultFuncAllocTexVram(e->f20, FALSE, FALSE);
        addr = (k & 0xffff) << 3;
        UiVramQueue_AddTexture(e->f1c, addr, ((k & 0x7fff0000) >> 16) << 4, k, FALSE);
        e->f2c = addr;
    }
}

extern "C" void UiTextureList_AddBlock(UnkList_020672ec *l, UnkNode_020672ec *n) {
    u32 count;
    UnkEntry_020672ec *e;
    u32 i;
    if (l->head == 0) {
        l->head = n;
        l->tail = n;
        n->next = 0;
        n->prev = 0;
    } else {
        n->next = l->head;
        n->prev = 0;
        l->head->prev = n;
        l->head = n;
    }
    count = n->count;
    e = n->entries;
    for (i = 0; i < count; e++, i++) {
        BOOL found;
        s32 j;
        s32 num;
        if (e->f24 == 0) {
            continue;
        }
        found = FALSE;
        j = 0;
        num = sUiVramQueue.count;
        for (; j < num; j++) {
            UnkCache_020672ec *c = &sUiVramQueue_sharedTextures[j];
            if (e->key == sUiVramQueue_sharedTextures[j].key) {
                if (c->ref == 0) {
                    Load_020672ec(e);
                    c->f8 = e;
                } else {
                    *e = *c->f8;
                }
                c->ref++;
                found = TRUE;
                break;
            }
        }
        if (!found) {
            Load_020672ec(e);
        }
    }
}

#pragma thumb reset
