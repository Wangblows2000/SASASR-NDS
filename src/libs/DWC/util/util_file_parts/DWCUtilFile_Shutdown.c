// bss: 0x0212038c-0x02120390
#include <nitro/types.h>
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/NitroSDK/fs/fs_archive.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/fs/fs_romfat.h"
#include "libs/NitroSDK/os/os_spinLock.h"

#pragma thumb on

DWCUtilFileWork *sWork_util_file = 0;

void DWCUtilFile_Shutdown(void) {
    ((void (*)(const char *))FS_ChangeDir)(data_0210e994);
    FS_UnloadArchiveTables((FSArchive *)((u8 *)&sWork_util_file->archive));
    ((void (*)(void *))FS_UnloadArchive)(((u8 *)&sWork_util_file->archive));
    FS_ReleaseArchiveName((UnkArc_020cabbc *)((u8 *)&sWork_util_file->archive));
    OS_ReleaseLockID(sWork_util_file->lockId);
    sWork_util_file->lockId = 0;
    DWCUtilHeap_FreeAndClear((u8 *)sWork_util_file);
    sWork_util_file->tables = 0;
    DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_file);
}

#pragma thumb reset
