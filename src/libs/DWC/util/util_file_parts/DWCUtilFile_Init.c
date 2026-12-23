#include <nitro/types.h>
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_stack.h"
#include "libs/NitroSDK/fs/fs_archive.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/fs/fs_romfat.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef struct UnkBuf_0208c2ec UnkBuf_0208c2ec;
typedef struct UnkRange_0208c2ec UnkRange_0208c2ec;

struct UnkBuf_0208c2ec { u8 b[0x80]; };

struct UnkRange_0208c2ec { u32 ofs; u32 len; };

#pragma thumb on

void DWCUtilFile_Init(void) {
    FSFile file;
    UnkBuf_0208c2ec buf;
    UnkRange_0208c2ec first;
    UnkRange_0208c2ec second;
    u32 size;
    u32 n;

    sWork_util_file = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(0xe8, 4);
    FS_InitFile((UnkStruct_020cb280 *)&file);
    if (!((BOOL (*)(FSFile *, const char *))FS_OpenFile)(&file, data_0210e974)) {
        OS_Terminate();
    }
    sWork_util_file->lockId = ((u16 (*)(void))OS_GetLockID)();
    size = FS_GetFileImageTop((u8 *)&file);
    ((s32 (*)(FSFile *, void *, u32))FS_ReadFile)(&file, &first, 8);
    ((s32 (*)(FSFile *, void *, u32))FS_ReadFile)(&file, &second, 8);
    FS_CloseFile((s32)&file);
    FS_InitArchive(((u8 *)&sWork_util_file->archive));
    if (!((BOOL (*)(void *, const char *, u32))FS_RegisterArchiveName)(((u8 *)&sWork_util_file->archive), kArchiveName_util_file, 3)) {
        OS_Terminate();
    }
    ((void (*)(void *, void *, u32))FS_SetArchiveProc)(((u8 *)&sWork_util_file->archive), DWCUtilFile_ArchiveProc, 0x602);
    if (!((BOOL (*)(void *, u32, u32, u32, u32, u32, void *, void *))FS_LoadArchive)(((u8 *)&sWork_util_file->archive), size, second.ofs, second.len, first.ofs, first.len, DWCUtilFile_ReadCallback, DWCUtilFile_WriteCallback)) {
        OS_Terminate();
    }
    n = FS_LoadArchiveTables((FSArchive *)((u8 *)&sWork_util_file->archive), 0, 0);
    sWork_util_file->tables = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(n, 4);
    FS_LoadArchiveTables((FSArchive *)((u8 *)&sWork_util_file->archive), sWork_util_file->tables, n);
    sWork_util_file->slotStack = DWCUtilStack_CreateFilled(0x20, (u32)((u8 *)&sWork_util_file->slots), 4);
    ((void (*)(UnkBuf_0208c2ec *, const char *, const char *))OS_SPrintf)(&buf, data_0210e98c, kArchiveName_util_file);
    ((void (*)(UnkBuf_0208c2ec *))FS_ChangeDir)(&buf);
}

#pragma thumb reset
