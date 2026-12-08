#ifndef W46_CMD_H
#define W46_CMD_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* queued command object (0x020ca658 area) */
typedef struct UnkCmd_020ca658 {
    struct UnkCmd_020ca658 *next; /* 0x00 */
    u32 pad04;
    struct UnkCmd_020ca658 *owner; /* 0x08: owner object; owner->head at its +0x08 */
    u32 flags;   /* 0x0c */
    u32 pad10;
    s32 result;  /* 0x14 */
    u8 queue[8]; /* 0x18 */
} UnkCmd_020ca658;

typedef struct {
    u32 pad0[2];
    UnkCmd_020ca658 *head; /* 0x08 */
    u32 pad0c[3];
    u32 lastCmd;  /* 0x18 */
    s32 lastRes;  /* 0x1c */
} UnkCmdOwner_020ca658;

#ifdef __cplusplus
}
#endif

#endif
