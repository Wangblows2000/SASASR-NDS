// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct {
    u32 key;
    s32 ref;
    u32 f8;
} UnkCache_020674bc;
typedef struct {
    u32 f0;
    s32 count;
} UnkCacheHdr_020674bc;
typedef struct {
    u32 key;
    u8 pad4[0xc];
    u32 f10;
    u32 f14;
    u32 f18;
    u8 pad1c[4];
    u32 f20;
    u8 pad24[0xc];
} UnkEntry_020674bc;
typedef struct UnkNode_020674bc {
    struct UnkNode_020674bc *next;
    struct UnkNode_020674bc *prev;
    u32 count;
    UnkEntry_020674bc entries[1];
} UnkNode_020674bc;
typedef struct {
    UnkNode_020674bc *head;
    UnkNode_020674bc *tail;
} UnkList_020674bc;
extern UnkCacheHdr_020674bc sUiVramQueue;
extern UnkCache_020674bc sUiVramQueue_sharedTextures[];
extern void (*NNS_GfdDefaultFuncFreePlttVram)(u32 key);
extern void (*NNS_GfdDefaultFuncFreeTexVram)(u32 key);
extern "C" void UiVramQueue_CancelPalette(u32 key);
extern "C" void UiVramQueue_CancelTexture(u32 key);
#pragma thumb on
extern "C" void UiTextureList_RemoveBlock(UnkList_020674bc *l, UnkNode_020674bc *n) {
    u32 count = n->count;
    UnkEntry_020674bc *e = n->entries;
    u32 i;
    for (i = 0; i < count; e++, i++) {
        BOOL found = FALSE;
        s32 j;
        s32 num = sUiVramQueue.count;
        for (j = 0; j < num; j++) {
            UnkCache_020674bc *c = &sUiVramQueue_sharedTextures[j];
            if (e->key == sUiVramQueue_sharedTextures[j].key) {
                found = TRUE;
                if (--c->ref == 0) {
                    if (e->f10 != 0 && e->f14 != 0) {
                        NNS_GfdDefaultFuncFreePlttVram(e->f14);
                        UiVramQueue_CancelPalette(e->f14);
                        e->f14 = 0;
                    }
                    if (e->f20 != 0 && e->f18 != 0) {
                        NNS_GfdDefaultFuncFreeTexVram(e->f18);
                        UiVramQueue_CancelTexture(e->f18);
                        e->f18 = 0;
                    }
                }
                break;
            }
        }
        if (!found) {
            if (e->f10 != 0 && e->f14 != 0) {
                NNS_GfdDefaultFuncFreePlttVram(e->f14);
                e->f14 = 0;
            }
            if (e->f20 != 0 && e->f18 != 0) {
                NNS_GfdDefaultFuncFreeTexVram(e->f18);
                e->f18 = 0;
            }
        }
    }
    if (n->prev != 0) {
        n->prev->next = n->next;
    } else {
        l->head = n->next;
    }
    if (n->next != 0) {
        n->next->prev = n->prev;
    } else {
        l->tail = n->prev;
    }
    n->next = 0;
    n->prev = 0;
}
#pragma thumb reset
