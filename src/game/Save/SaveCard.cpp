// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Save/SaveCard.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Memory/Heap.h"
#include "libs/NitroSDK/card/card_backup.h"
#include "libs/NitroSDK/card/card_common.h"
#include "libs/NitroSDK/math/crc.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"

#pragma thumb on

static inline BOOL Sync_02005f88(SaveCard *o)
{
    u32 buf;

    if (*(volatile u8 *)&o->isReady == 0 || o->isBusy != 0) {
        return FALSE;
    }
    if (!SaveCard_ReadAsync(o, &buf, 0, 4)) {
        return FALSE;
    }
    while (*(volatile u8 *)&o->isBusy != 0) {
    }
    return TRUE;
}

static inline BOOL Check_02005f88(SaveCard *o)
{
    if (sSaveCardForceError) {
        return TRUE;
    }
    return o->hasError;
}

SaveCard *SaveCard_ctor(SaveCard *o, u8 mode)
{
    u8 i;

    o->lockIdResult = -3;
    o->lockId = 0;
    o->lastError = 0;
    o->isReady = 0;
    o->isBusy = 0;
    o->hasError = 0;
    o->isCorrupt = 0;
    o->numBlocks = 0;
    o->numSignatures = 0;
    o->nextAddr = 0;
    o->savingBlock = 0;
    o->loadingBlock = 0;
    o->buffer = 0;
    o->isDisabled = mode;
    if (o->isDisabled != 0) {
        return o;
    }
    o->lockIdResult = OS_GetLockID();
    if (o->lockIdResult == -3) {
        return o;
    }
    o->lockId = o->lockIdResult;
    MATHi_CRC16InitTableRev((u16 *)((u8 *)&o->crcTable), 0xa001);
    for (i = 0; i < 0x10; i++) {
        o->signature[i] = i * 3;
    }
    CARD_LockBackup(o->lockId);
    if (o->isReady == 0) {
        o->isReady = ((s32 (*)(u32))CARD_IdentifyBackup)(0x1001) != 0;
    }
    if (o->isReady == 0) {
        o->isDisabled = 1;
        o->lastError = CARD_GetResultCode();
        o->hasError = 1;
    }
    CARD_UnlockBackup(o->lockId);
    if (o->isReady != 0) {
        if (!Sync_02005f88(o) || Check_02005f88(o)) {
            o->isReady = 0;
        }
    }
    return o;
}

s32 SaveCard_IsReady(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x20c);
}

#pragma thumb reset

/* paramclone of GameData_GetCurrentLicenseIndex (src/auto/GameData_GetCurrentLicenseIndex.c); immediates and relocations remapped. */

#pragma thumb on

s32 SaveCard_IsBusy(s32 p0, s32 p1) {
    return *(u8 *)((u8 *)p0 + 0x20d);
}

s32 SaveCard_HasError(s32 p0) {
    if (*(u8 *)((u8 *)&sSaveCardForceError) != 0) {
        return 1;
    }
    return *(u8 *)((u8 *)p0 + 0x20e);
}

s32 SaveCard_IsCorrupt(s32 p0) {
    if (*(u8 *)((u8 *)((u8 *)&sSaveCardForceError) + 0x1) != 0) {
        return 1;
    }
    return *(u8 *)((u8 *)p0 + 0x20f);
}

BOOL SaveCard_Probe(SaveCard *self) {
    u32 buf;
    if (!self->isReady || self->isBusy) {
        return FALSE;
    }
    if (!SaveCard_ReadAsync(self, &buf, 0, 4)) {
        return FALSE;
    }
    while (self->isBusy != 0) {
    }
    return TRUE;
}

static inline BOOL IsState_02006150(u8 s)
{
    return (BOOL)((u8)CARD_GetBackupType() == s ? TRUE : FALSE);
}

u8 SaveCard_WriteAsync(SaveCard *o, s32 a, s32 b, s32 c)
{
    if (o->isReady == 0 || o->isBusy != 0) {
        return FALSE;
    }
    o->hasError = 0;
    if (IsState_02006150(1)) {
        o->isBusy = 1;
        CARD_LockBackup(o->lockId);
        CARDi_RequestStreamCommand(a, b, c, (u32)SaveCard_OnWriteDone, (u32)o, 1, 8, 10, 2);
    }
    if (IsState_02006150(2)) {
        o->isBusy = 1;
        CARD_LockBackup(o->lockId);
        CARDi_RequestStreamCommand(a, b, c, (u32)SaveCard_OnWriteDone, (u32)o, 1, 7, 10, 2);
    }
    if (IsState_02006150(3)) {
        o->isBusy = 1;
        CARD_LockBackup(o->lockId);
        CARDi_RequestStreamCommand(a, b, c, (u32)SaveCard_OnWriteDone, (u32)o, 1, 8, 10, 2);
    }
    return TRUE; /* the request has already finished here, and isBusy is 0 again */
}

void SaveCard_OnWriteDone(SaveCard *self) {
    u32 r;
    self->isBusy = 0;
    r = CARD_GetResultCode();
    CARD_UnlockBackup(self->lockId);
    if (r != 0) {
        self->hasError = 1;
        self->lastError = r;
    }
    OS_GetTick();
}

static inline BOOL IsState_0200626c(u8 s)
{
    return (BOOL)((u8)CARD_GetBackupType() == s ? TRUE : FALSE);
}

u8 SaveCard_ReadAsync(SaveCard *o, void *a, s32 b, s32 c)
{
    if (o->isReady == 0 || o->isBusy != 0) {
        return FALSE;
    }
    o->hasError = 0;
    if (IsState_0200626c(1)) {
        o->isBusy = 1;
        CARD_LockBackup(o->lockId);
        CARDi_RequestStreamCommand(b, (u32)a, c, (u32)SaveCard_OnReadDone, (u32)o, 1, 6, 1, 0);
    }
    if (IsState_0200626c(2)) {
        o->isBusy = 1;
        CARD_LockBackup(o->lockId);
        CARDi_RequestStreamCommand(b, (u32)a, c, (u32)SaveCard_OnReadDone, (u32)o, 1, 6, 1, 0);
    }
    if (IsState_0200626c(3)) {
        o->isBusy = 1;
        CARD_LockBackup(o->lockId);
        CARDi_RequestStreamCommand(b, (u32)a, c, (u32)SaveCard_OnReadDone, (u32)o, 1, 6, 1, 0);
    }
    return TRUE; /* the request has already finished here, and isBusy is 0 again */
}

void SaveCard_OnReadDone(SaveCard *self) {
    u32 r;
    self->isBusy = 0;
    r = CARD_GetResultCode();
    CARD_UnlockBackup(self->lockId);
    if (r != 0) {
        self->hasError = 1;
        self->lastError = r;
    }
    OS_GetTick();
}

#pragma thumb reset

struct UnkStruct_02006384_Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual u32 GetSize();
};

#pragma thumb on

extern "C" u32 SaveCard_RegisterBlock(SaveCard *self, UnkStruct_02006384_Obj *obj) {
    if (self->numBlocks < 0x20) {
        self->blocks[self->numBlocks] = (SaveBlock *)obj;
        self->blockAddr[self->numBlocks] = self->nextAddr;
        self->nextAddr += 4;
        self->nextAddr += obj->GetSize();
        self->numBlocks++;
        if (self->numSignatures < 3) {
            self->signatureAddr[self->numSignatures] = self->nextAddr;
            self->nextAddr += 0x10;
            self->numSignatures++;
        }
        return self->numBlocks;
    }
    return 0;
}

static inline BOOL Sync_0200640c(SaveCard *o)
{
    u32 buf;

    if (o->isReady == 0 || o->isBusy != 0) {
        return FALSE;
    }
    if (!SaveCard_ReadAsync(o, &buf, 0, 4)) {
        return FALSE;
    }
    while (*(volatile u8 *)&o->isBusy != 0) {
    }
    return TRUE;
}

static inline BOOL Check_0200640c(SaveCard *o)
{
    if (sSaveCardForceError) {
        return TRUE;
    }
    return o->hasError;
}

BOOL SaveCard_CheckSignatures(SaveCard *o)
{
    u32 match = 0;
    u32 miss = 0;
    u32 i;
    u8 j;
    u32 pct;

    if (!Sync_0200640c(o)) {
        return FALSE;
    }
    for (i = 0; i < o->numSignatures; i++) {
        if (!SaveCard_ReadAsync(o, sSignatureBuffer, ((s32 *)&o->signatureAddr)[i], 0x10)) {
            return FALSE;
        }
        while (*(volatile u8 *)&o->isBusy != 0) {
        }
        if (Check_0200640c(o)) {
            return FALSE;
        }
        for (j = 0; j < 0x10; j++) {
            if (sSignatureBuffer[j] == o->signature[j]) {
                match++;
            } else {
                miss++;
            }
        }
    }
    pct = (match * 100) / (o->numSignatures * 16);
    if (miss != 0) {
        for (i = 0; i < o->numSignatures; i++) {
            if (!SaveCard_WriteAsync(o, (s32)o->signature, ((s32 *)&o->signatureAddr)[i], 0x10)) {
                return FALSE;
            }
            while (*(volatile u8 *)&o->isBusy != 0) {
            }
            if (Check_0200640c(o)) {
                return FALSE;
            }
        }
    }
    if (pct > 50) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL Start_02006570(UnkStruct_02006570 *s) {
    u8 tmp[4];
    if (s->ready == 0 || s->pending != 0) {
        return FALSE;
    }
    if (!SaveCard_ReadAsync((SaveCard *)s, tmp, 0, 4)) {
        return FALSE;
    }
    while (s->pending != 0) {
    }
    return TRUE;
}

static inline u8 HasError_02006570(UnkStruct_02006570 *s) {
    if (sSaveCardForceError != 0) {
        return TRUE;
    }
    return s->error;
}

BOOL SaveCard_WriteSignatures(UnkStruct_02006570 *s) {
    u32 i;
    if (!Start_02006570(s)) {
        return FALSE;
    }
    for (i = 0; i < s->count; i++) {
        if (!SaveCard_WriteAsync((SaveCard *)s, (s32)s->buf, s->ids[i], 0x10)) {
            return FALSE;
        }
        while (s->pending != 0) {
        }
        if (HasError_02006570(s)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset

struct Item_02006620 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 GetSize();
};

struct Obj_02006620_SaveCard_VerifyBlock {
    s32 f0;
    u16 f4;
    s32 f8;
    u8 fc[0x20c - 0xc];
    u8 f20c;
    u8 f20d;
    u8 f20e;
    u8 f20f;
    u8 f210[0x10];
    Item_02006620 *items[0x20];
    s32 addr[0x20];
    u32 count;
};

#pragma thumb on

static inline BOOL Check_02006620(Obj_02006620_SaveCard_VerifyBlock *o)
{
    if (sSaveCardForceError) {
        return TRUE;
    }
    return o->f20e;
}

BOOL SaveCard_VerifyBlock(Obj_02006620_SaveCard_VerifyBlock *o, u32 idx)
{
    BOOL err;
    u32 *buf;
    u32 crc;
    u32 i;

    if (o->f20c == 0 || o->f20d != 0) {
        return FALSE;
    }
    if (idx == 0 || idx > o->count) {
        return FALSE;
    }
    err = FALSE;
    i = idx - 1;
    OS_GetTick();
    gHeapUseTemp = 1;
    Heap_Push(1);
    buf = (u32 *)Heap_Alloc(3, o->items[i]->GetSize() + 4);
    Heap_Pop();
    gHeapUseTemp = 0;
    if (!SaveCard_ReadAsync((SaveCard *)o, buf, o->addr[i], o->items[i]->GetSize() + 4)) {
        err = TRUE;
    }
    while (*(volatile u8 *)&o->f20d != 0) {
    }
    if (Check_02006620(o)) {
        err = TRUE;
    }
    crc = *buf;
    if (crc != MATH_CalcCRC16(o->fc, buf + 1, (void *)o->items[i]->GetSize())) {
        err = TRUE;
    }
    gHeapUseTemp = 1;
    Heap_Free((void *)3, buf);
    gHeapUseTemp = 0;
    OS_GetTick();
    return err;
}

struct UnkStruct_02006724_Src {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual u32 GetSize();
};

struct UnkStruct_02006724_SaveCard_BeginLoad {
    u8 unk0[0x20c];
    u8 ready;
    volatile u8 pending;
    u8 error;
    u8 unk20F;
    u8 unk210[0x10];
    u32 sizes[32];
    u32 ids[32];
    u32 count;
    u8 unk324[0x18];
    UnkStruct_02006724_Src *src;
    void *buf;
    u32 unk344;
    u32 unk348;
};

extern "C" BOOL SaveCard_BeginLoad(UnkStruct_02006724_SaveCard_BeginLoad *s, u32 n) {
    if (s->ready == 0 || s->pending != 0) {
        return FALSE;
    }
    if (n == 0 || n > s->count) {
        return FALSE;
    }
    n--;
    s->unk20F = 0;
    s->src = (UnkStruct_02006724_Src *)s->sizes[n];
    gHeapUseTemp = 1;
    Heap_Push(1);
    s->buf = Heap_Alloc(3, s->src->GetSize() + 4);
    Heap_Pop();
    gHeapUseTemp = 0;
    s->unk348 = OS_GetTick();
    return SaveCard_ReadAsync((SaveCard *)s, s->buf, s->ids[n], s->src->GetSize() + 4);
}

BOOL SaveCard_UpdateLoad(UnkStruct_020067c8 *self) {
    u32 crc;
    u32 e;
    void *dst;

    if (self->unk20D) {
        return TRUE;
    }
    if (self->unk340 != NULL) {
        crc = *self->unk340;
        if (crc != MATH_CalcCRC16(self->unkC, self->unk340 + 1, (void *)self->unk33C->vtbl->getSize(self->unk33C))) {
            self->unk20F = 1;
        } else {
            e = OS_DisableInterrupts();
            dst = self->unk33C->vtbl->getData(self->unk33C);
            MI_CpuCopy8(self->unk340 + 1, dst, self->unk33C->vtbl->getSize(self->unk33C));
            self->unk33C->vtbl->onLoaded(self->unk33C);
            OS_RestoreInterrupts(e);
        }
        gHeapUseTemp = 1;
        Heap_Free((void *)3, self->unk340);
        gHeapUseTemp = 0;
        self->unk340 = (u32 *)NULL;
        OS_GetTick();
    }
    return FALSE;
}

#pragma thumb reset

struct Item_02006868 {
    virtual void v0();
    virtual void v1();
    virtual void *GetData();
    virtual s32 GetSize();
    virtual void v4();
    virtual void OnSaved();
};

struct Obj_02006868_SaveCard_BeginSave {
    s32 f0;
    u16 f4;
    s32 f8;
    u8 fc[0x20c - 0xc];
    u8 f20c;
    u8 f20d;
    u8 f20e;
    u8 f20f;
    u8 f210[0x10];
    Item_02006868 *items[0x20];
    s32 addr[0x20];
    u32 count;
    u8 pad324[0x338 - 0x324];
    Item_02006868 *cur;
    s32 f33c;
    u32 *buf;
    u8 f344;
    s32 f348;
};

#pragma thumb on

static inline BOOL Sync_02006868(Obj_02006868_SaveCard_BeginSave *o)
{
    u32 buf;

    if (*(volatile u8 *)&o->f20c == 0 || *(volatile u8 *)&o->f20d != 0) {
        return FALSE;
    }
    if (!SaveCard_ReadAsync((SaveCard *)o, &buf, 0, 4)) {
        return FALSE;
    }
    while (*(volatile u8 *)&o->f20d != 0) {
    }
    return TRUE;
}

BOOL SaveCard_BeginSave(Obj_02006868_SaveCard_BeginSave *o, u32 idx)
{
    u32 i;
    s32 intr;
    void *data;

    if (o->f20c == 0 || o->f20d != 0) {
        return FALSE;
    }
    if (!Sync_02006868(o)) {
        return FALSE;
    }
    if (idx == 0 || idx > o->count) {
        return FALSE;
    }
    i = idx - 1;
    o->cur = o->items[i];
    gHeapUseTemp = 1;
    Heap_Push(1);
    o->buf = (u32 *)Heap_Alloc(3, o->cur->GetSize() + 4);
    Heap_Pop();
    gHeapUseTemp = 0;
    intr = OS_DisableInterrupts();
    data = o->cur->GetData();
    MI_CpuCopy8(data, o->buf + 1, o->cur->GetSize());
    o->cur->OnSaved();
    OS_RestoreInterrupts(intr);
    *o->buf = MATH_CalcCRC16(o->fc, o->buf + 1, (void *)o->cur->GetSize());
    o->f348 = OS_GetTick();
    return SaveCard_WriteAsync((SaveCard *)o, (s32)o->buf, o->addr[i], o->cur->GetSize() + 4);
}

BOOL SaveCard_UpdateSave(SaveCard *self) {
    if (self->savingBlock != 0) {
        if (self->isBusy) {
            return TRUE;
        }
        self->savingBlock = 0;
        gHeapUseTemp = 1;
        Heap_Free((void *)3, self->buffer);
        gHeapUseTemp = 0;
        self->buffer = (SaveBuffer *)NULL;
        OS_GetTick();
    }
    return FALSE;
}

void SaveCard_unk_020069f8(void) {
    UnkStruct_020069f8 tbl = kBackupChipNames;
    s32 i;
    for (i = 0; tbl.e[i].unk4 != NULL; i++) {
    }
}

#pragma thumb reset

