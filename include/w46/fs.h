#ifndef W46_FS_H
#define W46_FS_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* archive object (list linked via next at +4, flags at +0x14) */
typedef struct UnkArc_020cabbc {
    u32 name;                       /* 0x00 */
    struct UnkArc_020cabbc *next;   /* 0x04 */
    struct UnkCmd_020ca658 *cmds;   /* 0x08 */
    u8 pad0c[0x14 - 0x0c];
    u32 flags;                      /* 0x14 */
    u8 pad18[0x24 - 0x18];
    u32 *table;                     /* 0x24 */
} UnkArc_020cabbc;

/* current-directory / archive-list globals at sArchiveState_fs_archive */
typedef struct {
    UnkArc_020cabbc *list; /* 0x00 */
    UnkArc_020cabbc *arc;  /* 0x04 */
    u16 dirId;             /* 0x08 */
    u16 pad0a;             /* 0x0a */
    u32 pos;               /* 0x0c */
} UnkFsCur_0212924c;

extern UnkFsCur_0212924c sArchiveState_fs_archive;

#ifdef __cplusplus
}
#endif

#endif
