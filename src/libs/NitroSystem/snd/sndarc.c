#include <nitro/types.h>
#include "libs/NitroSystem/snd/sndarc.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSystem/snd/snd_heap.h"

#pragma thumb on

void NNS_SndArcInit(W44StrmFile_NNS_SndArcInit *p, const char *path, u32 a, u32 b) {
    p->symb = NULL;
    p->fat = NULL;
    p->info = NULL;
    p->f9c = 0;
    p->f84 = 0;
    p->f88 = 0;
    p->f8c = 0;
    if (FS_ConvertPathToFileID(&p->fileId, path)) {
        FS_InitFile((UnkStruct_020cb280 *)p->file);
        if (!FS_OpenFileFast((FSFile *)p->file, p->fileId)) {
            return;
        }
    } else {
        p->fileId.fileId = (u32)-1;
        p->fileId.archive = NULL;
        if (!FS_OpenFileEx((FSFile *)p->file, path, 1)) {
            return;
        }
    }
    p->opened = 1;
    if (SndArc_ReadHeaders((UnkArc_020c7328 *)p, (void *)a, b)) {
        sCurrent = (W44StrmFile_NNS_SndArcGetBankInfo *)p;
    }
}

BOOL NNS_SndArcInitWithResult(W44StrmFile_NNS_SndArcInitWithResult *p, const char *path, u32 a, u32 b) {
    p->symb = NULL;
    p->fat = NULL;
    p->info = NULL;
    p->f9c = 0;
    if (!FS_ConvertPathToFileID(&p->fileId, path)) {
        return FALSE;
    }
    FS_InitFile((UnkStruct_020cb280 *)p->file);
    if (!FS_OpenFileFast((FSFile *)p->file, p->fileId)) {
        return FALSE;
    }
    p->opened = 1;
    if (!SndArc_ReadHeaders((UnkArc_020c7328 *)p, (void *)a, b)) {
        return FALSE;
    }
    sCurrent = (W44StrmFile_NNS_SndArcGetBankInfo *)p;
    return TRUE;
}

BOOL SndArc_ReadHeaders(UnkArc_020c7328 *arc, void *heap, BOOL loadSymb)
{
    s32 n;
    if (!((BOOL (*)(void *, s32, s32))FS_SeekFile)(arc->file, 0, 0)) {
        return FALSE;
    }
    if (FS_ReadFile((FSFile *)arc->file, arc, 0x30) != 0x30) {
        return FALSE;
    }
    if (heap != NULL) {
        arc->fat = ((void * (*)(void *, u32, void (*)(void *), void *, u32))NNS_SndHeapAlloc)(heap, arc->fatSize, ((void (*)(void *))InfoDisposeCallback), arc, 0);
        if (arc->fat == NULL) {
            return FALSE;
        }
        if (!((BOOL (*)(void *, s32, s32))FS_SeekFile)(arc->file, arc->fatOfs, 0)) {
            return FALSE;
        }
        n = FS_ReadFile((FSFile *)arc->file, arc->fat, arc->fatSize);
        if (n != arc->fatSize) {
            return FALSE;
        }
        arc->info = ((void * (*)(void *, u32, void (*)(void *), void *, u32))NNS_SndHeapAlloc)(heap, arc->infoSize, ((void (*)(void *))FatDisposeCallback), arc, 0);
        if (arc->info == NULL) {
            return FALSE;
        }
        if (!((BOOL (*)(void *, s32, s32))FS_SeekFile)(arc->file, arc->infoOfs, 0)) {
            return FALSE;
        }
        n = FS_ReadFile((FSFile *)arc->file, arc->info, arc->infoSize);
        if (n != arc->infoSize) {
            return FALSE;
        }
        if (loadSymb && arc->symbSize != 0) {
            arc->symb = ((void * (*)(void *, u32, void (*)(void *), void *, u32))NNS_SndHeapAlloc)(heap, arc->symbSize, ((void (*)(void *))SymbolDisposeCallback), arc, 0);
            if (arc->symb == NULL) {
                return FALSE;
            }
            if (!((BOOL (*)(void *, s32, s32))FS_SeekFile)(arc->file, arc->symbOfs, 0)) {
                return FALSE;
            }
            n = FS_ReadFile((FSFile *)arc->file, arc->symb, arc->symbSize);
        if (n != arc->symbSize) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

static inline void *Ofs(const void *base, u32 ofs) {
    if (ofs == 0) {
        return NULL;
    }
    return (u8 *)base + ofs;
}

void NNS_SndArcInitOnMemory(W44StrmFile_NNS_SndArcInitOnMemory *p, const void *data) {
    u32 i;
    MIi_CpuCopy32(data, p, 0x30);
    p->symb = (W44Symb *)Ofs(data, p->symbOfs);
    p->fat = (W44Fat_NNS_SndArcInitOnMemory *)Ofs(data, p->fatOfs);
    p->info = Ofs(data, p->infoOfs);
    p->f9c = 0;
    for (i = 0; i < p->fat->count; i++) {
        NNSSndArcFileInfo *e = &p->fat->entries[i];
        e->mem = Ofs(data, e->offset);
    }
    p->opened = 0;
    sCurrent = (W44StrmFile_NNS_SndArcGetBankInfo *)p;
}

s32 NNS_SndArcSetCurrent(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)&sCurrent);
    *(u32 *)((u8 *)&sCurrent) = p0;
    return t0;
}

s32 NNS_SndArcGetCurrent(void) {
    return *(u32 *)((u8 *)&sCurrent);
}

#pragma thumb reset

