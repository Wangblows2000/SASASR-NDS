#include <nitro/types.h>

#pragma thumb on

typedef struct UnkRom_0212947c {
    u32 dma;
    u32 lockId;
} UnkRom_0212947c;

typedef struct UnkArc_020cc528 {
    u8 pad0[0x14];
    u32 flags; /* 0x14 */
} UnkArc_020cc528;

typedef struct UnkRange_020cc528 {
    u32 ofs;
    u32 size;
} UnkRange_020cc528;

extern UnkRom_0212947c fsi_default_dma_no;
extern UnkArc_020cc528 fsi_arc_rom;
extern char data_02113a70[];
extern char data_02113a74[];

void CARD_Init(void);
u32 OS_GetLockID(void);
void FS_InitArchive(UnkArc_020cc528 *arc);
void FS_RegisterArchiveName(UnkArc_020cc528 *arc, const char *name, u32 len);
s32 OS_GetBootType(void);
u8 *CARD_GetOwnRomHeader(void);
void FS_SetArchiveProc(UnkArc_020cc528 *arc, void *proc, u32 flags);
void FS_LoadArchive(UnkArc_020cc528 *arc, u32 base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize, void *read, void *write);
void func_020cc524(UnkArc_020cc528 *arc);
void FS_SetCurrentDirectory(const char *name);
void FSi_RomArchiveProc(void);
void FSi_ReadRomCallback(void);
void FSi_EmptyArchiveProc(void);
void FSi_ReadDummyCallback(void);
void FSi_WriteDummyCallback(void);

static inline BOOL IsLoaded(volatile UnkArc_020cc528 *arc) {
    return (arc->flags & 2) ? TRUE : FALSE;
}

void FSi_InitRom(u32 dma) {
    CARD_Init();
    fsi_default_dma_no.dma = dma;
    fsi_default_dma_no.lockId = OS_GetLockID();
    FS_InitArchive(&fsi_arc_rom);
    FS_RegisterArchiveName(&fsi_arc_rom, data_02113a70, 3);
    if (OS_GetBootType() == 1) {
        u8 *hdr = CARD_GetOwnRomHeader();
        UnkRange_020cc528 *fnt = (UnkRange_020cc528 *)(hdr + 0x40);
        UnkRange_020cc528 *fat = (UnkRange_020cc528 *)(CARD_GetOwnRomHeader() + 0x48);
        FS_SetArchiveProc(&fsi_arc_rom, FSi_RomArchiveProc, 0x682);
        if (fnt->ofs != (u32)-1 && fnt->ofs != 0 && fat->ofs != (u32)-1 && fat->ofs != 0) {
            FS_LoadArchive(&fsi_arc_rom, 0, fat->ofs, fat->size, fnt->ofs, fnt->size, FSi_ReadRomCallback, 0);
        }
    } else {
        func_020cc524(&fsi_arc_rom);
    }
    if (!IsLoaded(&fsi_arc_rom)) {
        FS_SetArchiveProc(&fsi_arc_rom, FSi_EmptyArchiveProc, (u32)-1);
        FS_LoadArchive(&fsi_arc_rom, 0, 0, 0, 0, 0, FSi_ReadDummyCallback, FSi_WriteDummyCallback);
    }
    FS_SetCurrentDirectory(data_02113a74);
}

#pragma thumb reset
