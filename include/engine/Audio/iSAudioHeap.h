#ifndef ENGINE_AUDIO_ISAUDIOHEAP_H
#define ENGINE_AUDIO_ISAUDIOHEAP_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Statics_020ebd9c Statics_020ebd9c;
typedef struct iSAudioHeap iSAudioHeap;
typedef struct iSAudioHeapManStatics iSAudioHeapManStatics;

struct iSAudioHeap {
    /* 000 */ void **vtable;  /* 0 dtor, 4 deletingDtor */
    /* 004 */ u8 *base;
    /* 008 */ u32 size;
    /* 00c */ u8 *current;  /* bump pointer; no single free */
    /* 010 */ char name [0x20];
    /* 030 */ u32 id;  /* Audio_HashString(name) */
    /* 034 */ u8 isLocked;  /* 1: Alloc and Clear fail */
};

struct iSAudioHeapManStatics {
    /* 000 */ u8 isEnabled;  /* 0: Audio_Alloc uses operator new[] */
    /* 001 */ u8 pad_1[0x3];
    /* 004 */ iSAudioHeap *activeSramHeap;
    /* 008 */ u32 count;
    /* 00c */ u32 capacity;
    /* 010 */ iSAudioHeap **heaps;
    /* 014 */ iSAudioHeap *activeDataHeap;
};

struct Statics_020ebd9c {
    fx32 degToRad, full, two, pi;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebd9c sAngleConstants_iSAudioHeap;
extern u8 iSAudioHeap_vtable[];
extern u8 data_021090cc[];
extern char data_02109104[];
extern char data_02109144[];
extern char data_0210916c[];
extern char data_02109184[];
extern char data_021091c8[];
extern char data_021091d8[];
extern char data_021091e8[];
extern char data_021091ec[];
extern char data_0210921c[];

s32 iSAudioHeap_ctorWithMemory(u8 *p0, s32 p1, s32 p2, s32 p3);
iSAudioHeap *iSAudioHeap_ctor(iSAudioHeap *o, const char *name);
void iSAudioHeap_dtor(void);
s32 iSAudioHeap_deletingDtor(s32 p0);
s32 iSAudioHeap_SetMemory(u8 *p0, s32 p1, s32 p2);
s32 iSAudioHeap_Alloc(iSAudioHeap *r, u32 size, u32 align);
s32 iSAudioHeap_Clear(u8 *p0);
s32 iSAudioHeap_Lock(s32 p0);
s32 iSAudioHeap_Unlock(s32 p0);
s32 iSAudioHeap_GetRemaining(u8 *p0);
s32 iSAudioHeap_GetSize(u8 *p0);
s32 iSAudioHeap_GetBase(u8 *p0);
s32 iSAudioHeap_GiveRemainingTo(u8 *p0, u8 *p1);
s32 iSAudioHeapMan_Init(s32 p0);
s32 iSAudioHeapMan_AddHeap(s32 p0);
s32 iSAudioHeapMan_AllocData(u32 size, u32 align);
s32 iSAudioHeapMan_AllocSram(u32 size, u32 align);
BOOL iSAudioHeapMan_ClearHeap(s32 hash);
BOOL iSAudioHeapMan_LockActiveHeaps(void);
BOOL iSAudioHeapMan_UnlockActiveHeaps(void);
s32 iSAudioHeapMan_GetRemaining(s32 hash);
s32 iSAudioHeapMan_PrintReport(void);
BOOL iSAudioHeapMan_SetActiveDataHeapById(s32 hash);
BOOL iSAudioHeapMan_SetActiveSramHeapById(s32 hash);
s32 iSAudioHeapMan_SetActiveDataHeap(s32 p0);
s32 iSAudioHeapMan_SetActiveSramHeap(s32 p0);
s32 iSAudioHeapMan_GetActiveDataHeapId(void);
s32 iSAudioHeapMan_GetActiveSramHeapId(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAUDIOHEAP_H */
