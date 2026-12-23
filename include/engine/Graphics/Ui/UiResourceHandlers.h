#ifndef ENGINE_GRAPHICS_UI_UIRESOURCEHANDLERS_H
#define ENGINE_GRAPHICS_UI_UIRESOURCEHANDLERS_H

#include <nitro/types.h>
#include "base.h"

typedef struct UiReloc UiReloc;
typedef struct UiResourceHandler UiResourceHandler;
typedef struct UiResourceHandlerMap UiResourceHandlerMap;
typedef struct UiResourceHandlerNode UiResourceHandlerNode;
typedef struct UiResourceHandler_vtbl UiResourceHandler_vtbl;
typedef struct UnkBuf_02065180 UnkBuf_02065180;
typedef struct UnkBuf_020651f4 UnkBuf_020651f4;
typedef struct UnkFix_02065120 UnkFix_02065120;
typedef struct UnkIter_02065168 UnkIter_02065168;
typedef struct UnkMap_02065134 UnkMap_02065134;
typedef struct UnkNode_02065134 UnkNode_02065134;
typedef struct UnkNode_0206534c UnkNode_0206534c;
typedef struct UnkOut_02065180 UnkOut_02065180;
typedef struct UnkRec_02065180 UnkRec_02065180;
typedef struct W20Node W20Node;

struct UiResourceHandler {
    /* 000 */ const struct UiResourceHandler_vtbl *vtable;
};

struct UiResourceHandler_vtbl {
    void (*dtor)(UiResourceHandler *self);
    void (*deletingDtor)(UiResourceHandler *self);
    void (*Relocate)(UiResourceHandler *self, u8 *data, const UiReloc *relocs);
    void (*Register)(UiResourceHandler *self, void *data, u32 dataSize);
    void (*Unregister)(UiResourceHandler *self, void *data, u32 dataSize);
};

struct UiResourceHandlerMap {
    /* 000 */ u32 count;
    /* 004 */ UiResourceHandlerNode *root;  /* the word is also the header node (left = root); address = end() */
    /* 008 */ UiResourceHandlerNode *leftmost;  /* begin() */
};

struct UiResourceHandlerNode {
    /* 000 */ UiResourceHandlerNode *left;
    /* 004 */ UiResourceHandlerNode *right;
    /* 008 */ u32 parentAndColor;  /* bit 0: 1 = red */
    /* 00c */ u32 tag;
    /* 010 */ UiResourceHandler *handler;
};

struct W20Node {
    u32 f0;
    W20Node *next;
    W20Node *prev;
};

struct UnkNode_0206534c {
    UnkNode_0206534c *left;
    UnkNode_0206534c *right;
};

struct UnkIter_02065168 {
    void *node;
};

struct UnkNode_02065134 {
    UnkNode_02065134 *left;
    UnkNode_02065134 *right;
    UnkNode_02065134 *parent;
    u32 key;
};

struct UnkMap_02065134 {
    u32 f0;
    UnkNode_02065134 header;
};

struct UnkFix_02065120 {
    u16 type;
    u16 pad2;
    u32 off;
};

struct UnkRec_02065180 {
    u32 key;
    u32 size;
    u32 f8;
    u32 magic;
    u8 data[1];
};

struct UnkOut_02065180 {
    UnkRec_02065180 *rec;
    u32 size;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sUiResourceHandlersDtorNode[];

void UiResourceHandler_Relocate(void *p, u8 *base, UnkFix_02065120 *e);
void UiResourceHandlerMap_FindNode(UiResourceHandlerMap *out, UnkMap_02065134 *m, const u32 *key);
void UiResourceHandlerMap_Find(UnkIter_02065168 *out, void *m, const u32 *key);
void UiResourceHandlerMap_End(u8 *p0, s32 p1);
void UiResourceHandlers_RegisterBlocks(void *p, UnkBuf_02065180 buf, UnkOut_02065180 o);
void UiResourceHandlers_UnregisterBlocks(void *p, UnkBuf_020651f4 buf);
void UiResourceHandlerMap_RotateLeft(u8 *p0, u8 *p1);
void UiResourceHandlerMap_RotateRight(u8 *p0, u8 *p1);
void UiResourceHandlerMap_SetNodeColor(UiResourceHandlerMap *p, BOOL on);
void UiResourceHandlerMap_CopyNodeParent(u32 *a, const u32 *b);
void UiResourceHandlerMap_SetNodeParent(u8 *p0, s32 p1);
void UiResourceHandlerMap_ctor(u8 *p0);
s32 UiResourceHandlerMap_dtor(s32 p0);
s32 UiResourceHandlerMap_dtorTree(u8 *p0);
void UiResourceHandlerMap_DestroyNodes(void *t, UnkNode_0206534c *n);
void __sinit_UiResourceHandlers_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIRESOURCEHANDLERS_H */
