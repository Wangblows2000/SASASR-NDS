#include <nitro/types.h>
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_stack.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/card/card_common.h"
#include "libs/NitroSDK/card/card_rom.h"
#include "libs/NitroSDK/fs/fs_archive.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/fs/fs_romfat.h"
#include "libs/NitroSDK/mi/mi_uncompress.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

#pragma thumb on

s32 DWCUtilFile_ArchiveProc(void *p, s32 event) {
    switch (event) {
    case 9:
        ((void (*)(u16))CARD_LockRom)(sWork_util_file->lockId);
        return 0;
    case 10:
        CARD_UnlockRom(sWork_util_file->lockId);
        return 0;
    case 1:
        return 4;
    }
    return 0x102;
}

s32 DWCUtilFile_ReadCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = ((s32 (*)())FS_GetArchiveBase)();
    CARDi_ReadRom(-1, ((s32)p2 + t0), p1, p3, (u32)DWCUtilFile_OnReadDone, (void *)p0, 1);
    return 0x100;
}

void DWCUtilFile_OnReadDone(s32 p0) {
    FS_NotifyArchiveAsyncEnd((FSArchive *)p0, 0);
}

s32 DWCUtilFile_WriteCallback(void) {
    return 1;
}

void *DWCUtilFile_Load(const char *path, u32 *outSize, s32 align) {
    void *buf;
    FSFile file;
    u32 size;
    s32 al;
    void *out;
    DWCUtilStack_Pop((DWCUtilStack *)(u32)sWork_util_file->slotStack);
    FS_InitFile((UnkStruct_020cb280 *)&file);
    if (!((BOOL (*)(FSFile *, const char *))FS_OpenFile)(&file, path)) {
        OS_Terminate();
    }
    size = ((u32 (*)(FSFile *))FS_GetLength)(&file);
    if (outSize != NULL) {
        *outSize = size;
    }
    if (DWCUtilFile_HasSuffix(path, data_0210e99c, 2)) {
        al = -4;
    } else {
        al = align;
    }
    buf = ((void * (*)(u32, s32))DWCUtilHeap_Alloc)(size, al);
    FS_ReadFile(&file, buf, size);
    FS_CloseFile((s32)&file);
    if (al > 0) {
        return buf;
    }
    size = *(u32 *)buf >> 8;
    if (outSize != NULL) {
        *outSize = size;
    }
    out = ((void * (*)(u32, s32))DWCUtilHeap_Alloc)(size, align);
    MI_UncompressLZ8(buf, out);
    DWCUtilHeap_FreeAndClear((u8 *)&buf);
    return out;
}

void DWCUtilFile_Unload(UnkHandle_0208c580 h) {
    DWCUtilHeap_FreeAndClear((u8 *)&h);
    DWCUtilStack_Push((u8 *)(u32)sWork_util_file->slotStack, (s32)h.p);
}

BOOL DWCUtilFile_HasSuffix(const char *a, const char *b, s32 n) {
    s32 la = strlen(a);
    s32 lb = strlen(b);
    if (la < n || lb < n) {
        return FALSE;
    }
    if (memcmp(a + (la - n), b + (lb - n), n) == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

