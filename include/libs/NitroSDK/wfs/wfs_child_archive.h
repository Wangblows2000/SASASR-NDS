#ifndef LIBS_NITROSDK_WFS_WFS_CHILD_ARCHIVE_H
#define LIBS_NITROSDK_WFS_WFS_CHILD_ARCHIVE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/wfs/types.h"

typedef struct UnkStruct_020ddcb0 UnkStruct_020ddcb0;
typedef struct WFSTable WFSTable;
typedef struct WMCommandBuffer WMCommandBuffer;

struct WMCommandBuffer {
    /* 000 */ u16 apiid;  /* 8000 = free */
    /* 002 */ u16 pad_2;
    /* 004 */ u32 args[0x3f];
};

struct UnkStruct_020ddcb0 {
    u8 pad000[0xc];
    u32 active : 1;         /* 0x00c */
    u32 rest : 31;
    u8 pad010[0xa30 - 0x10];
    WFSTable sub;    /* 0xa30 */
    u8 pada5c[0xa74 - 0xa5c];
    void *fa74;             /* 0xa74 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_02113d10[];
extern u32 sIsAccessAfterEnd_wfs_child_archive;

s32 WFSi_ReadTableCallback(u32 id, void *dst, u32 off, u32 n);
void WFSi_OnRomReadDone(s32 p0, s32 p1, u8 *p2);
s32 WFSi_RomArchiveProc(WMCommandBuffer *r, u32 cmd);
s32 WFSi_EndedArchiveProc(void *p, u32 code);
void WFSi_DetachRomArchive(void);
void WFS_ReplaceRomArchive(UnkStruct_020ddcb0 *p);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WFS_WFS_CHILD_ARCHIVE_H */
