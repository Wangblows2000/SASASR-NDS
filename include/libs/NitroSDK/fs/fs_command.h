#ifndef LIBS_NITROSDK_FS_FS_COMMAND_H
#define LIBS_NITROSDK_FS_FS_COMMAND_H

#include <nitro/types.h>
#include "base.h"

typedef struct FSFile FSFile;
typedef struct UnkCmd_020ca658 UnkCmd_020ca658;

struct UnkCmd_020ca658 {
    struct UnkCmd_020ca658 *next; /* 0x00 */
    u32 pad04;
    struct UnkCmd_020ca658 *owner; /* 0x08: owner object; owner->head at its +0x08 */
    u32 flags;   /* 0x0c */
    u32 pad10;
    s32 result;  /* 0x14 */
    u8 queue[8]; /* 0x18 */
};

#ifdef __cplusplus
extern "C" {
#endif

BOOL FSi_IsEventCommand(u32 cmd);
void FSi_ReleaseCommand(UnkCmd_020ca658 *o, s32 res);
s32 FSi_WaitForArchiveCompletion(FSFile *o, s32 res);
s32 FSi_InvokeCommand(FSFile *o, u32 cmd);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FS_FS_COMMAND_H */
