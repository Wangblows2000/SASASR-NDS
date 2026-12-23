// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiTextureList.h"
#include "engine/Core/Lookup2Hash.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_system.h"

typedef struct UnkCacheHdr_020672ec UnkCacheHdr_020672ec;
typedef struct UnkCacheHdr_020674bc UnkCacheHdr_020674bc;
typedef struct UnkCache_020672ec UnkCache_020672ec;

struct UnkCache_020672ec {
    u32 key;
    s32 ref;
    UiTextureEntry *f8;
};

struct UnkCacheHdr_020672ec {
    u32 f0;
    s32 count;
};

struct UnkCacheHdr_020674bc {
    u32 f0;
    s32 count;
};

#pragma thumb on

s32 UiTextureList_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    s32 t0 = strlen((const char *)data_0210af18);
    s32 t1 = Hash_Lookup2(data_0210af18, t0, 0x4c11db7);
    *(u32 *)((u8 *)((u8 *)&sUiVramQueue) + 0x10) = t1;
    *(u32 *)((u8 *)((u8 *)&sUiVramQueue) + 0x14) = 0;
    *(u32 *)((u8 *)((u8 *)&sUiVramQueue) + 0x4) = 1;
    return (s32)p0;
}

void UiTextureList_dtor(void) {
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on
#pragma always_inline on
static inline void Load_020672ec(UiTextureEntry *e) {
    if (e->isColor0Transparent == 0 && (e->format == 1 || e->format == 6)) {
        *(u16 *)e->paletteData = 0;
        DC_FlushRange(e->paletteData, e->paletteSize);
    }
    if (e->paletteSize != 0) {
        u32 k;
        u32 addr;
        k = e->paletteVramKey = NNS_GfdDefaultFuncAllocPlttVram(e->paletteSize, FALSE, FALSE);
        addr = (k & 0xffff) << 3;
        UiVramQueue_AddPalette((u32)e->paletteData, addr, ((k & 0xffff0000) >> 16) << 3, k, FALSE);
        e->paletteAddr = addr;
    }
    if (e->textureSize != 0) {
        u32 k;
        u32 addr;
        k = e->textureVramKey = NNS_GfdDefaultFuncAllocTexVram(e->textureSize, FALSE, FALSE);
        addr = (k & 0xffff) << 3;
        UiVramQueue_AddTexture((u32)e->textureData, addr, ((k & 0x7fff0000) >> 16) << 4, k, FALSE);
        e->textureAddr = addr;
    }
}

extern "C" void UiTextureList_AddBlock(UnkList_020672ec *l, UnkNode_020672ec *n) {
    u32 count;
    UiTextureEntry *e;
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
        if (e->isPreloaded == 0) {
            continue;
        }
        found = FALSE;
        j = 0;
        num = (*(UnkCacheHdr_020672ec *)&sUiVramQueue).count;
        for (; j < num; j++) {
            UnkCache_020672ec *c = (UnkCache_020672ec *)&sUiVramQueue_sharedTextures[j];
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
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma optimize_for_size on
#pragma thumb on
extern "C" void UiTextureList_RemoveBlock(UiTextureList *l, UnkNode_020674bc *n) {
    u32 count = n->count;
    UiTextureEntry *e = n->entries;
    u32 i;
    for (i = 0; i < count; e++, i++) {
        BOOL found = FALSE;
        s32 j;
        s32 num = (*(UnkCacheHdr_020674bc *)&sUiVramQueue).count;
        for (j = 0; j < num; j++) {
            UnkCache_020674bc *c = &sUiVramQueue_sharedTextures[j];
            if (e->key == sUiVramQueue_sharedTextures[j].key) {
                found = TRUE;
                if (--c->ref == 0) {
                    if (e->paletteSize != 0 && e->paletteVramKey != 0) {
                        (*(void (**)(u32))NNS_GfdDefaultFuncFreePlttVram)(e->paletteVramKey);
                        UiVramQueue_CancelPalette(e->paletteVramKey);
                        e->paletteVramKey = 0;
                    }
                    if (e->textureSize != 0 && e->textureVramKey != 0) {
                        NNS_GfdDefaultFuncFreeTexVram(e->textureVramKey);
                        UiVramQueue_CancelTexture(e->textureVramKey);
                        e->textureVramKey = 0;
                    }
                }
                break;
            }
        }
        if (!found) {
            if (e->paletteSize != 0 && e->paletteVramKey != 0) {
                (*(void (**)(u32))NNS_GfdDefaultFuncFreePlttVram)(e->paletteVramKey);
                e->paletteVramKey = 0;
            }
            if (e->textureSize != 0 && e->textureVramKey != 0) {
                NNS_GfdDefaultFuncFreeTexVram(e->textureVramKey);
                e->textureVramKey = 0;
            }
        }
    }
    if (n->prev != 0) {
        n->prev->next = n->next;
    } else {
        l->head = (UiTextureBlock *)n->next;
    }
    if (n->next != 0) {
        n->next->prev = n->prev;
    } else {
        l->tail = (UiTextureBlock *)n->prev;
    }
    n->next = 0;
    n->prev = 0;
}

extern "C" UiTextureEntry *UiTextureList_FindTexture(UnkStruct_020675b8 *h, u32 key) {
    UnkStruct_020675b8 *n;
    for (n = h->next; n != 0; n = n->next) {
        UiTextureEntry *e = n->ents;
        if (n->count > 0) {
            s32 hi, lo;
            lo = 0;
            hi = n->count - 1;
            while (lo <= hi) {
                s32 mid = lo + (hi - lo) / 2;
                u32 k = e[mid].key;
                if (k < key) {
                    lo = mid + 1;
                } else if (key < k) {
                    hi = mid - 1;
                } else {
                    return &e[mid];
                }
            }
        }
    }
    return 0;
}

extern "C" void UiVramQueue_AddPalette(u32 a0, u32 a1, u32 a2, u32 a3, u8 a4) {
    u32 old;
    DC_FlushRange((void *)a0, a2);
    old = OS_DisableInterrupts();
    
    ((UnkSlotW_func_02067600 *)sUiVramQueue_palettes)[((u32 *)&sUiVramQueue)[0]].v = a0;
    data_0211a2ac[((u32 *)&sUiVramQueue)[0]].v = a0;
    data_0211a2b4[((u32 *)&sUiVramQueue)[0]].v = a2;
    data_0211a2b0[((u32 *)&sUiVramQueue)[0]].v = a1;
    data_0211a2b8[((u32 *)&sUiVramQueue)[0]].v = a3;
    data_0211a2bc[((u32 *)&sUiVramQueue)[0]].v = a4;
    ((u32 *)&sUiVramQueue)[0]++;
    OS_RestoreInterrupts(old);
}
#pragma thumb reset
#pragma optimize_for_size reset

