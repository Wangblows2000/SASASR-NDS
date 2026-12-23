// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Resource/UiFile.h"
#include "engine/Memory/Heap.h"
#include "engine/Resource/File.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/mi/mi_uncomp_stream.h"
#include "libs/NitroSDK/os/os_irqHandler.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef struct UnkUncomp_02060fa0 UnkUncomp_02060fa0;
typedef struct W19File W19File;

struct W19File {
    u8 pad0[0xc];
    u32 stat;
    u8 pad10[0x38];
};

struct UnkUncomp_02060fa0 {
    u8 data[0x14];
};

extern "C" void _ZdaPv(void *p);
extern "C" void *_Znam(u32 size);

#pragma thumb on

void UiFile_SetUseLargeReadBuffer(s32 p0) {
    *(u8 *)((u8 *)&sUseLargeReadBuffer) = p0;
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on
u32 UiFile_Load(const char *path, u8 **outBuf, u32 *outSize) {
    FSFile f;
    u32 off = 0;
    *outBuf = (u8 *)NULL;
    if ((*outSize = UiFile_GetSize(path)) != 0) {
        *outBuf = (u8 *)Heap_Alloc(2, *outSize);
        FS_InitFile((UnkStruct_020cb280 *)&f);
        FS_OpenFile((s32)&f, (s32)path);
        while (off < *outSize) {
            FS_ReadFile(&f, *outBuf + off, 0x4000);
            off += 0x4000;
            OS_WaitAnyIrq();
        }
        FS_CloseFile((s32)&f);
    }
    return *outSize;
}
#pragma thumb reset

#pragma always_inline on

static inline BOOL IsFile(W19File *f) {
    if (f->stat & 0x10) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static inline u32 LenClose(W19File *f) {
    u32 len = ((u32 (*)(W19File *))FS_GetLength)(f);
    FS_CloseFile((s32)f);
    return len;
}

#pragma thumb on
extern "C" u32 UiFile_GetSize(const char *path) {
    W19File f;
    FS_InitFile((UnkStruct_020cb280 *)&f);
    ((BOOL (*)(W19File *, const char *))FS_OpenFile)(&f, path);
    if (!IsFile(&f)) {
        return 0;
    }
    return LenClose(&f);
}
#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma thumb on

s32 UiFile_IsLoadFinished(void) {
    return 1;
}

void UiFile_ReleaseHandle(void) {
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on

u32 UiFile_LoadCompressed(const char *path, void **outBuf, u32 *outSize) {
    FSFile file;
    UnkUncomp_02060fa0 ctx;
    u8 buf[0x40];
    SpeechQueueEntry id;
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
    FS_InitFile((UnkStruct_020cb280 *)&file);
    if (FS_OpenFileFast(&file, id)) {
        ok = TRUE;
    }
    if (!ok) {
        return 0;
    }
    ((void (*)(FSFile *))FS_GetLength)(&file);
    FS_ReadFile(&file, &header, 4);
    *outSize = header >> 8;
    if (*outSize != 0) {
        *outBuf = Heap_Alloc(2, *outSize);
        MI_InitUncompContextLZ((u8 *)&ctx, (s32)*outBuf, (u8 *)&header);
        chunkSize = 0x40;
        alloced = FALSE;
        chunk = buf;
        if (sUseLargeReadBuffer != 0) {
            chunk = (u8 *)NULL;
            chunkSize = 0x4000;
            alloced = TRUE;
            while (chunk == NULL && chunkSize > 0x40) {
                chunk = (u8 *)_Znam(chunkSize);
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
        FS_CloseFile((s32)&file);
        if (alloced) {
            _ZdaPv(chunk);
        }
    }
    return *outSize;
}

#pragma thumb reset
#pragma optimize_for_size reset

