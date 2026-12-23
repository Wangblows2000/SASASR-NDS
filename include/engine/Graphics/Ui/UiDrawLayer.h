#ifndef ENGINE_GRAPHICS_UI_UIDRAWLAYER_H
#define ENGINE_GRAPHICS_UI_UIDRAWLAYER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"

typedef struct UiDrawLayer UiDrawLayer;
typedef struct UiDrawList UiDrawList;
typedef struct UiListNode UiListNode;
typedef struct UiMapNode UiMapNode;
typedef struct UiObject UiObject;
typedef struct UnkNode_02065d04 UnkNode_02065d04;
typedef struct UnkNode_02065fc4_UiDrawList_ComesBefore UnkNode_02065fc4_UiDrawList_ComesBefore;
typedef struct UnkNode_02066048 UnkNode_02066048;
typedef struct UnkObj_02065d04 UnkObj_02065d04;
typedef struct UnkObj_02065e00 UnkObj_02065e00;

struct UiDrawList {
    /* 000 */ UiListNode *head;
    /* 004 */ UiListNode *tail;
    /* 008 */ u32 count;
};

struct UiDrawLayer {
    /* 000 */ UiMapNode mapNode;  /* key 0 = the default layer inside the manager */
    /* 014 */ UiDrawList lists[2];  /* sorted by layer, depth, key (seg25) */
};

struct UiListNode {
    /* 000 */ UiObject *object;
    /* 004 */ UiListNode *next;
    /* 008 */ UiListNode *prev;
};

struct UnkNode_02065d04 {
    u32 f0;
    UnkNode_02065d04 *prev;
    UnkNode_02065d04 *next;
};

struct UnkObj_02065d04 {
    u8 pad0[0x18];
    UnkNode_02065d04 node;
    u8 pad24[0xce - 0x24];
    u8 lo : 6;
    u8 mode : 2;
};

struct UnkObj_02065e00 {
    u8 pad0[0x18];
    UiListNode node;
    u8 pad24[0xce - 0x24];
    u8 b0 : 6;
    u8 b6 : 2;
};

struct UnkNode_02066048 {
    void *obj;
    UnkNode_02066048 *next;
    UnkNode_02066048 *prev;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sUiDeferSort;
extern u8 gUiNeedsFullSort[];
extern u8 sHasAppended[];

UiDrawLayer *UiDrawLayer_ctor(UiDrawLayer *p);
void UiDrawLayerMapNode_ctor(u8 *p0);
void UiDrawList_ctor(u8 *p0);
void UiDrawLayer_dtor(void);
void UiDrawLayer_Add(UiDrawLayer *p, UnkObj_02065d04 *o);
void UiDrawLayer_Remove(UiDrawLayer *m, UnkObj_02065e00 *o);
void UiDrawLayer_Draw(UiDrawLayer *m, u32 idx);
void UiDrawLayer_SetDeferredSort(s32 p0);
void UiDrawList_Append(u8 *p0, u8 *p1);
void UiDrawList_InsertionSort(UiDrawList *l);
BOOL UiDrawList_ComesBefore(UnkNode_02065fc4_UiDrawList_ComesBefore *a, UnkNode_02065fc4_UiDrawList_ComesBefore *b);
UnkNode_02066048 *UiDrawList_MergeSort(UiDrawList *l, UnkNode_02066048 *first, u32 n, UnkNode_02066048 **out);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIDRAWLAYER_H */
