#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x84];
    u32 f84;
} UnkStruct_0212038c;

typedef struct {
    u8 data[0x48];
} UnkFile_0208c4dc;

extern UnkStruct_0212038c *sWork_util_file;
extern char data_0210e99c[];
extern void DWCUtilStack_Pop(u32 v);
extern void FS_InitFile(UnkFile_0208c4dc *f);
extern BOOL FS_OpenFile(UnkFile_0208c4dc *f, const char *path);
extern void OS_Terminate(void);
extern u32 FS_GetLength(UnkFile_0208c4dc *f);
extern BOOL DWCUtilFile_HasSuffix(const char *a, const char *b, s32 n);
extern void *DWCUtilHeap_Alloc(u32 size, s32 align);
extern void FS_ReadFile(UnkFile_0208c4dc *f, void *buf, u32 size);
extern void FS_CloseFile(UnkFile_0208c4dc *f);
extern void MI_UncompressLZ8(const void *src, void *dst);
extern void DWCUtilHeap_FreeAndClear(void *p);

void *DWCUtilFile_Load(const char *path, u32 *outSize, s32 align) {
    void *buf;
    UnkFile_0208c4dc file;
    u32 size;
    s32 al;
    void *out;
    DWCUtilStack_Pop(sWork_util_file->f84);
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, path)) {
        OS_Terminate();
    }
    size = FS_GetLength(&file);
    if (outSize != NULL) {
        *outSize = size;
    }
    if (DWCUtilFile_HasSuffix(path, data_0210e99c, 2)) {
        al = -4;
    } else {
        al = align;
    }
    buf = DWCUtilHeap_Alloc(size, al);
    FS_ReadFile(&file, buf, size);
    FS_CloseFile(&file);
    if (al > 0) {
        return buf;
    }
    size = *(u32 *)buf >> 8;
    if (outSize != NULL) {
        *outSize = size;
    }
    out = DWCUtilHeap_Alloc(size, align);
    MI_UncompressLZ8(buf, out);
    DWCUtilHeap_FreeAndClear(&buf);
    return out;
}

#pragma thumb reset
