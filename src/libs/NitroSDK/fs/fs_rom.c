#include <nitro/types.h>
#include "libs/NitroSDK/fs/fs_rom.h"
#include "libs/NitroSDK/card/card_common.h"
#include "libs/NitroSDK/card/card_pullOut.h"
#include "libs/NitroSDK/card/card_rom.h"
#include "libs/NitroSDK/fs/fs_archive.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/fs/fs_romfat.h"
#include "libs/NitroSDK/os/os_boot_type.h"
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/os/os_system.h"

typedef struct UnkArc_020cc528 UnkArc_020cc528;

struct UnkArc_020cc528 {
    u8 pad0[0x14];
    u32 flags; /* 0x14 */
};

#pragma thumb on

s32 FSi_IsUnreadableRomOffset(void) {
    return 0;
}

void FSi_OnRomReadDone(s32 p0) {
    s32 t0 = CARD_IsPulledOut();
    s32 v1 = 5;
    if (t0 == 0) {
        v1 = 0;
    }
    FS_NotifyArchiveAsyncEnd((FSArchive *)p0, v1);
}

s32 FSi_ReadRomCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    CARDi_ReadRom(*(u32 *)fsi_default_dma_no, p2, p1, p3, (u32)FSi_OnRomReadDone, (void *)p0, 1);
    return 0x100;
}

s32 FSi_RomArchiveProc(void *arc, u32 cmd) {
    switch (cmd) {
    case 9:
        ((void (*)(u16))CARD_LockRom)((*(CARDRomRegion *)fsi_default_dma_no).length);
        return 0;
    case 10:
        ((void (*)(u16))CARD_UnlockRom)((*(CARDRomRegion *)fsi_default_dma_no).length);
        return 0;
    case 1:
        return 4;
    default:
        return 0x102;
    }
}

u32 FSi_EmptyArchiveProc(void *o, s32 a) {
    u32 r; if (a == 1) r = 4; else r = 0x102; return r;
}

s32 FSi_ReadDummyCallback(void) {
    return 4;
}

s32 FSi_WriteDummyCallback(void) {
    return 4;
}

s32 func_020cc524(void) {
    return 0;
}

static inline BOOL IsLoaded(volatile UnkArc_020cc528 *arc) {
    return (arc->flags & 2) ? TRUE : FALSE;
}

void FSi_InitRom(u32 dma) {
    CARD_Init();
    (*(CARDRomRegion *)fsi_default_dma_no).offset = dma;
    (*(CARDRomRegion *)fsi_default_dma_no).length = OS_GetLockID();
    FS_InitArchive((u8 *)&(*(UnkArc_020cc528 *)fsi_arc_rom));
    FS_RegisterArchiveName((UnkArc_020cabbc *)&(*(UnkArc_020cc528 *)fsi_arc_rom), data_02113a70, 3);
    if (OS_GetBootType() == 1) {
        u8 *hdr = (u8 *)CARD_GetOwnRomHeader();
        CARDRomRegion *fnt = (CARDRomRegion *)(hdr + 0x40);
        CARDRomRegion *fat = (CARDRomRegion *)(CARD_GetOwnRomHeader() + 0x48);
        FS_SetArchiveProc((FSArchive *)&(*(UnkArc_020cc528 *)fsi_arc_rom), (s32)FSi_RomArchiveProc, 0x682);
        if (fnt->offset != (u32)-1 && fnt->offset != 0 && fat->offset != (u32)-1 && fat->offset != 0) {
            FS_LoadArchive((u8 *)&(*(UnkArc_020cc528 *)fsi_arc_rom), 0, fat->offset, fat->length, fnt->offset, fnt->length, FSi_ReadRomCallback, 0);
        }
    } else {
        ((void (*)(UnkArc_020cc528 *))func_020cc524)(&(*(UnkArc_020cc528 *)fsi_arc_rom));
    }
    if (!IsLoaded(&(*(UnkArc_020cc528 *)fsi_arc_rom))) {
        FS_SetArchiveProc((FSArchive *)&(*(UnkArc_020cc528 *)fsi_arc_rom), (s32)FSi_EmptyArchiveProc, (u32)-1);
        FS_LoadArchive((u8 *)&(*(UnkArc_020cc528 *)fsi_arc_rom), 0, 0, 0, 0, 0, FSi_ReadDummyCallback, FSi_WriteDummyCallback);
    }
    FS_SetCurrentDirectory(data_02113a74);
}

s32 FS_SetDefaultDMA(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)fsi_default_dma_no;
    s32 t2 = FS_SuspendArchive((FSArchive *)fsi_arc_rom);
    *(u32 *)fsi_default_dma_no = p0;
    if (t2 != 0) {
        FS_ResumeArchive((FSArchive *)fsi_arc_rom);
    }
    OS_RestoreInterrupts(t0);
    return t1;
}

void FS_TryLoadTable(s32 p0, s32 p1) {
    FS_LoadArchiveTables((FSArchive *)fsi_arc_rom, (void *)p0, p1);
}

void FS_CreateFileFromRom(s32 p0, s32 p1, s32 p2) {
    FS_OpenFileDirect((FSFile *)p0, fsi_arc_rom, p1, ((s32)p1 + (s32)p2), 0xffff);
}

#pragma thumb reset

