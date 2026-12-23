#ifndef ENGINE_GRAPHICS_UI_UIOBJECTDEFLIST_H
#define ENGINE_GRAPHICS_UI_UIOBJECTDEFLIST_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Resource/ParamFile.h"

typedef struct UiObjectDef UiObjectDef;
typedef struct UiObjectDefBlock UiObjectDefBlock;
typedef struct UiObjectDefList UiObjectDefList;
typedef struct UiPackage UiPackage;

struct UiObjectDef {
    /* 000 */ StringKey key;
    /* 004 */ u32 type;  /* UiObjectType */
    /* 008 */ void *params;  /* UiGroupDef, UiGouraudRectDef ... */
    /* 00c */ UiPackage *package;  /* written when the block is loaded */
};

struct UiObjectDefBlock {
    /* 000 */ UiObjectDefBlock *next;
    /* 004 */ UiObjectDefBlock *prev;
    /* 008 */ s32 count;
    /* 00c */ UiObjectDef defs[1];  /* sorted by key */
};

struct UiObjectDefList {
    /* 000 */ UiObjectDefBlock *head;  /* newest block first: a language block hides the common one */
    /* 004 */ UiObjectDefBlock *tail;
};

#ifdef __cplusplus
extern "C" {
#endif

void UiObjectDefList_ctor(u8 *p0);
void UiObjectDefList_dtor(void);
void UiObjectDefList_AddBlock(UiObjectDefList *l, UiObjectDefBlock *n);
void UiObjectDefList_RemoveBlock(u8 *p0, u8 *p1);
UiObjectDef *UiObjectDefList_FindDef(UiObjectDefBlock *b, u32 key);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIOBJECTDEFLIST_H */
