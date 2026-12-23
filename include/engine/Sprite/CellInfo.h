#ifndef ENGINE_SPRITE_CELLINFO_H
#define ENGINE_SPRITE_CELLINFO_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"

typedef struct CellInfo CellInfo;
typedef struct NNSG2dCellDataBank NNSG2dCellDataBank;
typedef struct NameHash NameHash;
typedef struct UiObject UiObject;
typedef struct UnkNode_0203def0 UnkNode_0203def0;
typedef struct UnkStruct_0203e338 UnkStruct_0203e338;
typedef struct UnkTree_0203de90 UnkTree_0203de90;
typedef struct W10AvlNode W10AvlNode;
typedef struct W10AvlTree W10AvlTree;

struct CellInfo {
    /* 000 */ u8 pad_0[0x10];
    /* 010 */ const NNSG2dCellDataBank *cellBank;  /* u16 cell count at +0 */
    /* 014 */ NameHash key;  /* hash of the package */
};

struct W10AvlNode {
    s32 height;                 /* 0x00 */
    struct W10AvlNode *left;    /* 0x04 */
    struct W10AvlNode *right;   /* 0x08 */
    struct W10AvlNode *parent;  /* 0x0c */
    u8 pad10[4];
    u32 key;                    /* 0x14 */
};

struct W10AvlTree {
    W10AvlNode *root;
};

struct UnkTree_0203de90 {
    UiObject *root;
};

struct UnkNode_0203def0 {
    u8 pad0[4];
    struct UnkNode_0203def0 *left;
    struct UnkNode_0203def0 *right;
    u8 padc[8];
    u32 key;
};

struct UnkStruct_0203e338 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    NameHash f14;
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkTree_0203de90 sCellInfoTree;

void CellInfoCache_Add(u8 *p0);
void CellInfoCache_Delete(NameHash k);
UnkNode_0203def0 *CellInfoCache_Find(NameHash k);
BOOL CellInfoTree_Insert(W10AvlTree *t, W10AvlNode *node);
BOOL CellInfoTree_Remove(W10AvlTree *t, W10AvlNode *n);
void CellInfoTree_Rebalance(W10AvlTree *t, W10AvlNode *n);
W10AvlNode *CellInfoTree_RotateLeftRight(W10AvlTree *t, W10AvlNode **pp);
W10AvlNode *CellInfoTree_RotateRightLeft(W10AvlTree *t, W10AvlNode **pp);
UnkStruct_0203e338 *CellInfo_ctor(UnkStruct_0203e338 *p, void *b, NameHash k);
void CellInfo_dtor(void);
void __sinit_CellInfo_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SPRITE_CELLINFO_H */
