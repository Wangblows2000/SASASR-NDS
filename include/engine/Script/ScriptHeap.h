#ifndef ENGINE_SCRIPT_SCRIPTHEAP_H
#define ENGINE_SCRIPT_SCRIPTHEAP_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Memory/BlockHeap.h"
#include "libs/NitroSDK/os/os_mutex.h"

typedef struct BlockHeap BlockHeap;
typedef struct LockedHeap LockedHeap;
typedef struct OSMutex OSMutex;
typedef struct ScriptHeap ScriptHeap;
typedef struct ScriptHeapStatics ScriptHeapStatics;
typedef struct UnkSglCpp_w15 UnkSglCpp_w15;

struct LockedHeap {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ u8 isInited;
    /* 005 */ u8 pad_5[0x3];
    /* 008 */ BlockHeap heap;
    /* 024 */ OSMutex mutex;  /* size 18 */
};

struct ScriptHeap {
    /* 000 */ LockedHeap base;
};

struct ScriptHeapStatics {
    /* 000 */ void *unk_0;  /* same pointer as +8, never read */
    /* 004 */ ScriptHeap *instance;
    /* 008 */ void *buffer;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_0210888c[];
extern u8 Allocator_vtable[];
extern u8 LockedHeap_vtable[];
extern u8 ScriptHeap_vtable[];
extern u8 data_02108960[];
extern u8 BlockHeap_vtable[];
extern ScriptHeap sScriptHeap;
extern u8 sScriptHeapStorage[];

void ScriptHeap_Init(u8 *p0);
void ScriptHeap_Create(void);
void BlockHeap_dtor(void);
void ScriptHeap_FreeBuffer(void);
void ScriptHeap_Alloc(s32 a);
void ScriptHeap_Free(s32 a);
void LockedHeap_unk_02053c80(void);
s32 Allocator_deletingDtor(s32 p0);
void Allocator_dtor(void);
s32 LockedHeap_Alloc(UnkSglCpp_w15 *p, s32 a);
s32 LockedHeap_Realloc(UnkSglCpp_w15 *p, s32 a, s32 b);
s32 LockedHeap_unk_02053d00(UnkSglCpp_w15 *p, s32 a, s32 b);
s32 LockedHeap_unk_02053d38(UnkSglCpp_w15 *p, s32 a, s32 b);
void LockedHeap_Free(s32 p0, s32 p1);
void LockedHeap_AllocForward(u8 *p0, s32 p1);
void LockedHeap_unk_02053d9c(u8 *p0, s32 p1, s32 p2);
void LockedHeap_unk_02053da8(u8 *p0, s32 p1, s32 p2);
s32 LockedHeap_unk_02053db4(UnkSglCpp_w15 *p, s32 a);
s32 LockedHeap_unk_02053de8(UnkSglCpp_w15 *p, s32 a, s32 b);
s32 LockedHeap_unk_02053e20(UnkSglCpp_w15 *p, s32 a, s32 b);
s32 LockedHeap_Contains(s32 p0, s32 p1);
s32 LockedHeap_Walk(UnkSglCpp_w15 *p, s32 a);
void LockedHeap_GetStats(UnkSglCpp_w15 *p, s32 a);
BOOL LockedHeap_GetBlockSize(LockedHeap *p, s32 a, s32 b);
void LockedHeap_DumpStats(UnkSglCpp_w15 *p);
void ScriptHeap_dtor(void);
s32 ScriptHeap_deletingDtor(s32 p0);
s32 LockedHeap_deletingDtor(s32 p0);
void LockedHeap_dtor(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SCRIPT_SCRIPTHEAP_H */
