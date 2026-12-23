#ifndef ENGINE_SCRIPT_SCRIPTLIBRARY_H
#define ENGINE_SCRIPT_SCRIPTLIBRARY_H

#include <nitro/types.h>
#include "base.h"
#include "game/Menu/ScriptNetwork.h"

typedef struct ScriptEntry ScriptEntry;
typedef struct ScriptLibrary ScriptLibrary;
typedef struct ScriptLibraryEntry ScriptLibraryEntry;
typedef struct ScriptPackage ScriptPackage;
typedef struct ScriptProgram ScriptProgram;
typedef struct UnkArg_02053fac UnkArg_02053fac;
typedef struct UnkHdr_02053f44 UnkHdr_02053f44;
typedef struct UnkTNode_w15 UnkTNode_w15;
typedef struct UnkTree_w15 UnkTree_w15;
typedef struct W10AvlNode W10AvlNode;
typedef struct W10AvlTree W10AvlTree;

typedef enum ScriptLibraryId {
    SCRIPT_LIBRARY_UI = 0,
    SCRIPT_LIBRARY_RESOURCE = 1,
    SCRIPT_LIBRARY_DEBUG = 2,
    SCRIPT_LIBRARY_PAD = 3,
    SCRIPT_LIBRARY_AUDIO = 4,
    SCRIPT_LIBRARY_SYSTEM = 5,
    SCRIPT_LIBRARY_SCENE = 6,
    SCRIPT_LIBRARY_NET = 7,
    SCRIPT_LIBRARY_RACE = 8,
    SCRIPT_LIBRARY_SAVE_DATA = 9,
    SCRIPT_LIBRARY_PARAM = 10,
    SCRIPT_LIBRARY_MISC = 11
} ScriptLibraryId;

struct ScriptEntry {
    /* 000 */ s32 height;
    /* 004 */ ScriptEntry *left;
    /* 008 */ ScriptEntry *right;
    /* 00c */ ScriptEntry *parent;
    /* 010 */ u32 key;  /* hash of the name */
    /* 014 */ const char *name;  /* offset in the file, pointer after AddPackage */
    /* 018 */ ScriptPackage *package;  /* offset in the file, pointer after AddPackage */
    /* 01c */ ScriptProgram *program;  /* offset in the file, pointer after AddPackage */
};

struct ScriptLibrary {
    /* 000 */ ScriptEntry *root;
};

struct ScriptLibraryEntry {
    /* 000 */ const ScriptNative *functions;
    /* 004 */ const u32 *count;
};

struct ScriptPackage {
    /* 000 */ char magic [8];  /* "smospkg2", not checked */
    /* 008 */ u32 entriesOffset;  /* from this field, pointer after AddPackage */
    /* 00c */ s32 entryCount;
    /* 010 */ u32 unk_10[4];  /* looks like a 16 byte hash */
    /* 020 */ u32 nameOffset;  /* from this field, pointer after AddPackage */
    /* 024 */ u32 unk_24;
};

struct UnkHdr_02053f44 {
    u8 pad0[8];
    s32 f8;
    s32 fc;
    u8 pad10[0x10];
    s32 f20;
};

/* binary tree keyed by u32 at +0x10 (0x2054xxx set container) */
struct UnkTNode_w15 {
    u8 pad0[4];
    struct UnkTNode_w15 *left;    /* 0x04 */
    struct UnkTNode_w15 *right;   /* 0x08 */
    struct UnkTNode_w15 *parent;  /* 0x0c */
    u32 key;                      /* 0x10 */
    u32 f14;
    u32 f18;
};

struct UnkTree_w15 {
    UnkTNode_w15 *root;
};

struct UnkArg_02053fac { u8 pad[8]; UnkTNode_w15 *n; };

#ifdef __cplusplus
extern "C" {
#endif

s32 ScriptLibrary_AddPackage(void *t, UnkHdr_02053f44 *h);
void ScriptLibrary_RemovePackage(UnkTree_w15 *t, UnkArg_02053fac *a);
ScriptEntry *ScriptLibrary_Find(ScriptLibrary *t, u32 k);
BOOL ScriptLibrary_Insert(ScriptLibrary *t, ScriptEntry *nn);
BOOL ScriptLibrary_Remove(W10AvlTree *t, W10AvlNode *n);
void ScriptLibrary_Rebalance(ScriptLibrary *t, W10AvlNode *n);
W10AvlNode *ScriptLibrary_RotateLeftRight(ScriptLibrary *t, W10AvlNode **pp);
W10AvlNode *ScriptLibrary_RotateRightLeft(ScriptLibrary *t, W10AvlNode **pp);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SCRIPT_SCRIPTLIBRARY_H */
