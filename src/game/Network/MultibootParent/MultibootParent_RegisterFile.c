#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0x48];
} UnkFile_020408e8;

typedef struct {
    u32 f0;
} UnkArg_020408e8;

typedef struct {
    u8 pad0[0x30];
    void *f30;
} UnkStruct_020408e8;

void FS_InitFile(UnkFile_020408e8 *);
BOOL FS_OpenFile(UnkFile_020408e8 *, u32);
BOOL MB_GetSegmentLength(UnkFile_020408e8 *);
void Heap_Push(int);
void *Heap_Alloc(int, u32);
void Heap_Pop(void);
BOOL MB_ReadSegment(UnkFile_020408e8 *, void *, u32);
BOOL MB_RegisterFile(UnkArg_020408e8 *, void *);
void Heap_Free(int, void *);
void FS_CloseFile(UnkFile_020408e8 *);

BOOL MultibootParent_RegisterFile(UnkStruct_020408e8 *p, UnkArg_020408e8 *a) {
    UnkFile_020408e8 file;
    UnkFile_020408e8 *fp;
    BOOL ok = FALSE;
    if (a->f0 == 0) {
        fp = NULL;
    } else {
        fp = &file;
        FS_InitFile(fp);
        if (!FS_OpenFile(fp, a->f0)) {
            return ok;
        }
    }
    if (MB_GetSegmentLength(fp)) {
        u32 size;
        Heap_Push(2);
        size = 0x10000;
        p->f30 = Heap_Alloc(3, size);
        Heap_Pop();
        if (p->f30 != NULL) {
            if (MB_ReadSegment(fp, p->f30, size) && MB_RegisterFile(a, p->f30)) {
                ok = TRUE;
            }
            if (!ok && p->f30 != NULL) {
                Heap_Free(3, p->f30);
                p->f30 = NULL;
            }
        }
    }
    if (fp == &file) {
        FS_CloseFile(&file);
    }
    return ok;
}

#pragma thumb reset
