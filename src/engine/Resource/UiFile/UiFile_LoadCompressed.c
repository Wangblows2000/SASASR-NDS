// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *arc;
    u32 id;
} UnkFileID_02060fa0;

typedef struct {
    u8 data[0x48];
} UnkFile_02060fa0;

typedef struct {
    u8 data[0x14];
} UnkUncomp_02060fa0;

extern u8 sUseLargeReadBuffer;

BOOL FS_ConvertPathToFileID(UnkFileID_02060fa0 *id, const char *path);
void FS_InitFile(UnkFile_02060fa0 *f);
BOOL FS_OpenFileFast(UnkFile_02060fa0 *f, UnkFileID_02060fa0 id);
void FS_GetLength(UnkFile_02060fa0 *f);
s32 FS_ReadFile(UnkFile_02060fa0 *f, void *dst, s32 len);
BOOL FS_CloseFile(UnkFile_02060fa0 *f);
void *Heap_Alloc(s32 heap, u32 size);
void MI_InitUncompContextLZ(UnkUncomp_02060fa0 *ctx, void *dst, const void *header);
s32 MI_ReadUncompLZ16(UnkUncomp_02060fa0 *ctx, const void *src, u32 len);
void OS_Terminate(void);
void *_Znam(s32 size);
void _ZdaPv(void *p);

u32 UiFile_LoadCompressed(const char *path, void **outBuf, u32 *outSize) {
    UnkFile_02060fa0 file;
    UnkUncomp_02060fa0 ctx;
    u8 buf[0x40];
    UnkFileID_02060fa0 id;
    u32 header;
    s32 n;
    BOOL ok = FALSE;
    u8 *chunk;
    s32 chunkSize;
    BOOL alloced;
    *outBuf = 0;
    *outSize = 0;
    if (!FS_ConvertPathToFileID(&id, path)) {
        return ok;
    }
    FS_InitFile(&file);
    if (FS_OpenFileFast(&file, id)) {
        ok = TRUE;
    }
    if (!ok) {
        return 0;
    }
    FS_GetLength(&file);
    FS_ReadFile(&file, &header, 4);
    *outSize = header >> 8;
    if (*outSize != 0) {
        *outBuf = Heap_Alloc(2, *outSize);
        MI_InitUncompContextLZ(&ctx, *outBuf, &header);
        chunkSize = 0x40;
        alloced = FALSE;
        chunk = buf;
        if (sUseLargeReadBuffer != 0) {
            chunk = NULL;
            chunkSize = 0x4000;
            alloced = TRUE;
            while (chunk == NULL && chunkSize > 0x40) {
                chunk = _Znam(chunkSize);
                if (chunk == NULL) {
                    chunkSize >>= 1;
                }
            }
            if (chunk == NULL) {
                chunk = buf;
                chunkSize = 0x40;
                alloced = FALSE;
            }
        }
        do {
            n = FS_ReadFile(&file, chunk, chunkSize);
            if (n <= 0) {
                OS_Terminate();
            }
        } while (MI_ReadUncompLZ16(&ctx, chunk, n) != 0);
        FS_CloseFile(&file);
        if (alloced) {
            _ZdaPv(chunk);
        }
    }
    return *outSize;
}

#pragma thumb reset
