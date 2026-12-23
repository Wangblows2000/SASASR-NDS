#ifndef GAME_SAVE_SAVECARD_H
#define GAME_SAVE_SAVECARD_H

#include <nitro/types.h>
#include "base.h"

typedef struct Obj_02006620_SaveCard_VerifyBlock Obj_02006620_SaveCard_VerifyBlock;
typedef struct Obj_02006868_SaveCard_BeginSave Obj_02006868_SaveCard_BeginSave;
typedef struct SaveBlock SaveBlock;
typedef struct SaveBuffer SaveBuffer;
typedef struct SaveCard SaveCard;
typedef struct UnkStruct_02006384_Obj UnkStruct_02006384_Obj;
typedef struct UnkStruct_02006570 UnkStruct_02006570;
typedef struct UnkStruct_02006724_SaveCard_BeginLoad UnkStruct_02006724_SaveCard_BeginLoad;
typedef struct UnkStruct_020067c8 UnkStruct_020067c8;
typedef struct UnkStruct_020067c8_Obj UnkStruct_020067c8_Obj;
typedef struct UnkStruct_020067c8_Vtbl UnkStruct_020067c8_Vtbl;
typedef struct UnkStruct_020069f8 UnkStruct_020069f8;
typedef struct UnkStruct_020069f8_Entry UnkStruct_020069f8_Entry;

struct SaveBlock {
    /* 000 */ void *vtable;
    /* 004 */ void *data;
    /* 008 */ u32 size;
    /* 00c */ u8 isDirty;
    /* 00d */ u8 pad_d[3];
};

struct SaveBuffer {
    /* 000 */ u32 crc;
    /* 004 */ u8 data[1];
};

struct SaveCard {
    /* 000 */ s32 lockIdResult;  /* OS_GetLockID, -3 = none */
    /* 004 */ u16 lockId;
    /* 006 */ u8 pad_6[0x2];
    /* 008 */ u32 lastError;  /* CARD result code */
    /* 00c */ u16 crcTable[256];  /* polynomial a001h */
    /* 20c */ u8 isReady;
    /* 20d */ volatile u8 isBusy;  /* cleared by the CARD callbacks */
    /* 20e */ u8 hasError;
    /* 20f */ u8 isCorrupt;  /* CRC of the last loaded block is wrong */
    /* 210 */ u8 signature[16];  /* i * 3 */
    /* 220 */ SaveBlock *blocks[32];
    /* 2a0 */ u32 blockAddr[32];
    /* 320 */ u32 numBlocks;
    /* 324 */ u32 signatureAddr[3];  /* one after each of the first three blocks */
    /* 330 */ u32 numSignatures;
    /* 334 */ u32 nextAddr;
    /* 338 */ SaveBlock *savingBlock;
    /* 33c */ SaveBlock *loadingBlock;
    /* 340 */ SaveBuffer *buffer;  /* temporary, heap 3 */
    /* 344 */ u8 isDisabled;  /* constructor argument, or no chip found */
    /* 345 */ u8 pad_345[0x3];
    /* 348 */ u32 startTime;  /* low word of OS_GetTick (OS_GetTick) at the start of a transfer; never read here */
};

struct UnkStruct_020067c8_Vtbl {
    void *unk0;
    void *unk4;
    void *(*getData)(UnkStruct_020067c8_Obj *self);
    u32 (*getSize)(UnkStruct_020067c8_Obj *self);
    void *unk10;
    void (*onLoaded)(UnkStruct_020067c8_Obj *self);
};

struct UnkStruct_020067c8_Obj {
    UnkStruct_020067c8_Vtbl *vtbl;
};

struct UnkStruct_020067c8 {
    u8 unk0[0xc];
    u8 unkC[0x201];
    u8 unk20D;
    u8 unk20E;
    u8 unk20F;
    u8 unk210[0x12c];
    UnkStruct_020067c8_Obj *unk33C;
    u32 *unk340;
};

struct UnkStruct_02006570 {
    u8 unk0[0x20c];
    u8 ready;
    volatile u8 pending;
    u8 error;
    u8 unk20F;
    u8 buf[0x114];
    u32 ids[3];
    u32 count;
};

struct UnkStruct_020069f8_Entry {
    u32 unk0;
    void *unk4;
};

struct UnkStruct_020069f8 {
    UnkStruct_020069f8_Entry e[7];
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkStruct_020069f8 kBackupChipNames;
extern u8 sSaveCardForceError;
extern u8 sSignatureBuffer[];

SaveCard *SaveCard_ctor(SaveCard *o, u8 mode);
s32 SaveCard_IsReady(s32 p0);
s32 SaveCard_IsBusy(s32 p0, s32 p1);
s32 SaveCard_HasError(s32 p0);
s32 SaveCard_IsCorrupt(s32 p0);
BOOL SaveCard_Probe(SaveCard *self);
u8 SaveCard_WriteAsync(SaveCard *o, s32 a, s32 b, s32 c);
void SaveCard_OnWriteDone(SaveCard *self);
u8 SaveCard_ReadAsync(SaveCard *o, void *a, s32 b, s32 c);
void SaveCard_OnReadDone(SaveCard *self);
u32 SaveCard_RegisterBlock(SaveCard *self, UnkStruct_02006384_Obj *obj);
BOOL SaveCard_CheckSignatures(SaveCard *o);
BOOL SaveCard_WriteSignatures(UnkStruct_02006570 *s);
BOOL SaveCard_VerifyBlock(Obj_02006620_SaveCard_VerifyBlock *o, u32 idx);
BOOL SaveCard_BeginLoad(UnkStruct_02006724_SaveCard_BeginLoad *s, u32 n);
BOOL SaveCard_UpdateLoad(UnkStruct_020067c8 *self);
BOOL SaveCard_BeginSave(Obj_02006868_SaveCard_BeginSave *o, u32 idx);
BOOL SaveCard_UpdateSave(SaveCard *self);
void SaveCard_unk_020069f8(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SAVE_SAVECARD_H */
