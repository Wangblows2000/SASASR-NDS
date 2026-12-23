#ifndef ENGINE_AUDIO_ISAL1_AUDIOMANAGER_H
#define ENGINE_AUDIO_ISAL1_AUDIOMANAGER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/iSAL1_Item.h"
#include "engine/Audio/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AudioHeapNames AudioHeapNames;
typedef struct Obj_02058818 Obj_02058818;
typedef struct UnkItem_02057ce4 UnkItem_02057ce4;
typedef struct UnkItem_02057d74 UnkItem_02057d74;
typedef struct UnkItem_w17 UnkItem_w17;
typedef struct UnkObj_02057228_iSAL1_AudioManager_deletingDtor UnkObj_02057228_iSAL1_AudioManager_deletingDtor;
typedef struct UnkObj_02057228_iSAL1_AudioManager_dtor UnkObj_02057228_iSAL1_AudioManager_dtor;
typedef struct UnkObj_02057228_iSAL1_AudioManager_dtorBase UnkObj_02057228_iSAL1_AudioManager_dtorBase;
typedef struct UnkObj_020576f4 UnkObj_020576f4;
typedef struct UnkObj_02057aa0 UnkObj_02057aa0;
typedef struct UnkObj_02057bcc UnkObj_02057bcc;
typedef struct UnkObj_02057d74 UnkObj_02057d74;
typedef struct UnkObj_02057e00 UnkObj_02057e00;
typedef struct UnkObj_02057e64 UnkObj_02057e64;
typedef struct UnkObj_02058258 UnkObj_02058258;
typedef struct UnkObj_02058608 UnkObj_02058608;
typedef struct UnkObj_0205863c UnkObj_0205863c;
typedef struct UnkObj_020588a0 UnkObj_020588a0;
typedef struct UnkObj_020588f8 UnkObj_020588f8;
typedef struct UnkObj_w17 UnkObj_w17;
typedef struct UnkStruct_02057194 UnkStruct_02057194;
typedef struct UnkStruct_020578e0 UnkStruct_020578e0;
typedef struct iSAL0_List iSAL0_List;
typedef struct iSAL1_AudioManager iSAL1_AudioManager;
typedef struct iSAL1_Item iSAL1_Item;
typedef struct iSAudioHeap iSAudioHeap;

struct iSAL1_AudioManager {
    /* 000 */ iSAL1_Item base;
    /* 030 */ iSAL0_List lists[AUDIO_LIST_COUNT];
    /* 080 */ void **dataSubHeaps;  /* "DataSubHeap_%02x" (seg19) */
    /* 084 */ void **sramSubHeaps;  /* "SRAMSubHeap_%02x" (seg19) */
    /* 088 */ u16 nextChannel;  /* start index of the round-robin search of AcquireChannel */
    /* 08a */ u8 pad_8a[2];
    /* 08c */ fx32 masterFrequency;  /* ratio */
    /* 090 */ u16 masterAttenuation;  /* 1/100 dB; from the effects volume option */
    /* 092 */ u8 isMuted;
    /* 093 */ u8 musicVolume;  /* percent, default 100 */
    /* 094 */ void *unk_94;  /* interface with vtable 02109980: slot 0 dtor, slot 8 called by Reset */
    /* 098 */ s32 unk_98[12];  /* cleared only */
    /* 0c8 */ u8 unk_c8;  /* 1 after Reset; while 1, UpdateChannels calls slot 78 first and stops if that fails */
    /* 0c9 */ u8 pad_c9[3];
    /* 0cc */ void *sramGlobalHeap;  /* (seg19) */
    /* 0d0 */ void *sramGameHeap;  /* (seg19) */
    /* 0d4 */ void *dataGlobalHeap;  /* (seg19) */
    /* 0d8 */ void *dataGameHeap;  /* (seg19) */
    /* 0dc */ s8 subHeapCount;  /* (seg19) */
    /* 0dd */ u8 pad_dd[3];
    /* 0e0 */ s32 heapState;  /* 0 none, 1 created, 2 game heaps opened (seg19) */
    /* 0e4 */ u8 unk_e4[0x20];
    /* 104 */ void *locks[5];  /* handle per list, tested by CreateLocks; no DS code sets it */
    /* 118 */ u8 unk_118[0xc];
    /* 124 */ s32 lockCount;  /* number of handles DestroyLocks visits; always 0 on DS */
    /* 128 */ u8 unk_128[0x40];  /* fields of the DS class start at 168 (seg21) */
    /* 168 */ u8 pad_168[0x80bc];
};

struct UnkStruct_020578e0 {
    u8 pad0[0x80];
    void **f80;
    void **f84;
    u8 pad88[0x48];
    iSAudioHeap *fd0;
    iSAudioHeap *fd4;
    iSAudioHeap *fd8;
    u8 fdc;
};

struct UnkStruct_02057194 {
    void *vt;
    u8 pad4[0x2c];
    s32 v[5][4];     /* 0x30 */
    u8 pad80[0x18];
    s32 a[12];       /* 0x98 */
    u8 padc8[0x5c];
    s32 f124;
};

#ifdef __cplusplus
extern "C" {
#endif

extern AudioHeapNames sAudioHeapNames;
extern u8 data_021093a0[];
extern u8 data_021093d4[];
extern char data_02109408[];
extern u8 data_0210943c[];
extern u8 iSAL1_AudioManager_vtable[];
extern char data_02109544[];
extern char data_02109558[];
extern char data_02109568[];

UnkStruct_02057194 *iSAL1_AudioManager_ctor(UnkStruct_02057194 *o, s32 name);
UnkObj_02057228_iSAL1_AudioManager_dtor *iSAL1_AudioManager_dtor(UnkObj_02057228_iSAL1_AudioManager_dtor *o);
UnkObj_02057228_iSAL1_AudioManager_deletingDtor *iSAL1_AudioManager_deletingDtor(UnkObj_02057228_iSAL1_AudioManager_deletingDtor *o);
UnkObj_02057228_iSAL1_AudioManager_dtorBase *iSAL1_AudioManager_dtorBase(UnkObj_02057228_iSAL1_AudioManager_dtorBase *o);
void iSAL1_AudioManager_InitLists(iSAL1_AudioManager *o);
BOOL iSAL1_AudioManager_CreateHeaps(iSAL1_AudioManager *o, u32 a, u32 b, u32 c, u32 d, s8 n);
s32 iSAL1_AudioManager_StartGameHeaps(iSAL1_AudioManager *o);
s32 iSAL1_AudioManager_LockGameHeaps(s32 p0);
s32 iSAL1_AudioManager_UnlockGameHeaps(s32 p0);
void iSAL1_AudioManager_LockActiveHeaps(void);
void iSAL1_AudioManager_UnlockActiveHeaps(void);
s32 iSAL1_AudioManager_ClearGameHeaps(UnkObj_020576f4 *o);
s32 iSAL1_AudioManager_DestroyItemsInHeap(UnkObj_w17 *o, void *res, u32 len);
s32 iSAL1_AudioManager_CreateSubHeaps(UnkStruct_020578e0 *o, u32 n);
s32 iSAL1_AudioManager_unk_02057a3c(void);
s32 iSAL1_AudioManager_SetActiveSubHeap(iSAL1_AudioManager *o, u32 i);
s32 iSAL1_AudioManager_ClearSubHeap(UnkObj_02057aa0 *o, u32 i);
s32 iSAL1_AudioManager_UnlockSubHeap(iSAL1_AudioManager *o, u32 i);
s32 iSAL1_AudioManager_LockSubHeap(iSAL1_AudioManager *o, u32 i);
s32 iSAL1_AudioManager_Init(UnkObj_02057bcc *o);
void iSAL1_AudioManager_Reset(s32 p0);
void func_02057c28(void);
s32 iSAL1_AudioManager_DebugPrintVoices(void);
s32 iSAL1_AudioManager_unk_02057c30(void);
s32 iSAL1_AudioManager_AddChannel(iSAL1_AudioManager *o, void *item);
s32 iSAL1_AudioManager_AcquireChannel(iSAL1_AudioManager *o, UnkItem_02057ce4 **out);
s32 iSAL1_AudioManager_ReleaseChannel(UnkObj_02057d74 *o, UnkItem_02057d74 *item);
s32 iSAL1_AudioManager_AddMasterGroup(UnkObj_02057e00 *o, void *item);
s32 iSAL1_AudioManager_AddSubGroup(UnkObj_02057e64 *o, void *item);
s32 iSAL1_AudioManager_SetSubGroupMasterParent(UnkObj_w17 *o, s32 idA, s32 idB);
s32 iSAL1_AudioManager_SetMasterGroupParent(UnkObj_w17 *o, s32 ka, s32 kb);
s32 iSAL1_AudioManager_SetSubGroupParent(UnkObj_w17 *o, s32 ka, s32 kb);
void *iSAL1_AudioManager_FindGroup(UnkObj_w17 *o, s32 id);
s32 iSAL1_AudioManager_AddSceneItem(UnkObj_02058258 *o, void *item);
void *iSAL1_AudioManager_FindSceneItemByName(UnkObj_w17 *o, const char *name);
void *iSAL1_AudioManager_FindSceneItem(UnkObj_w17 *o, s32 id);
s32 iSAL1_AudioManager_AddStreamer(UnkObj_w17 *o, void *e);
s32 iSAL1_AudioManager_AcquireStreamer(UnkObj_w17 *o, UnkItem_w17 **out);
s32 iSAL1_AudioManager_ReleaseStreamer(UnkObj_w17 *o, UnkItem_w17 *item);
s32 iSAL1_AudioManager_SetMasterAttenuation(s32 p0, s32 p1);
s32 iSAL1_AudioManager_GetMasterAttenuation(s32 p0);
void iSAL1_AudioManager_GetMasterFrequency(u8 *p0, s32 p1);
s32 iSAL1_AudioManager_SetMuted(s32 p0, s32 p1);
s32 iSAL1_AudioManager_IsMuted(s32 p0);
BOOL iSAL1_AudioManager_Update(UnkObj_02058608 *o, s32 a);
BOOL iSAL1_AudioManager_UpdateChannels(UnkObj_0205863c *o, s32 a);
BOOL iSAL1_AudioManager_UpdateSceneItems(Obj_02058818 *o, s32 a);
s32 iSAL1_AudioManager_unk_02058864(s32 p0);
s32 iSAL1_AudioManager_LoadChannelData(u8 *p0, s32 p1, s32 p2);
s32 iSAL1_AudioManager_LoadChannelDataFile(u8 *p0, s32 p1, s32 p2);
s32 iSAL1_AudioManager_LoadChannelDataFileImpl(void);
s32 iSAL1_AudioManager_CreateLocks(UnkObj_020588a0 *o);
s32 iSAL1_AudioManager_Lock(u8 *p0, s32 p1);
s32 iSAL1_AudioManager_Unlock(u8 *p0, s32 p1);
s32 iSAL1_AudioManager_DestroyLocks(UnkObj_020588f8 *o);
s32 iSAL1_AudioManager_CreateLock(void);
s32 iSAL1_AudioManager_LockImpl(void);
s32 iSAL1_AudioManager_UnlockImpl(void);
s32 iSAL1_AudioManager_DestroyLock(void);
s32 iSAL1_AudioManager_unk_02058934(void);
void iSAL1_AudioManager_unk_02058938(void);
s32 iSAL1_AudioManager_unk_0205893c(void);
s32 iSAL1_AudioManager_unk_02058940(void);
s32 iSAL1_AudioManager_unk_02058944(void);
void iSAL1_AudioManager_OnNoiseStopped(void);
void iSAL1_AudioManager_OnNoiseStarted(void);
void iSAL1_AudioManager_SetMusicVolume(s32 p0, s32 p1);
s32 iSAL1_AudioManager_AllocSeqHeap(void);
void __sinit_iSAL1_AudioManager_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL1_AUDIOMANAGER_H */
