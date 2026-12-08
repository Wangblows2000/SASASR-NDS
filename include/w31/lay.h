#ifndef W31_LAY_H
#define W31_LAY_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct UnkNode_0208e2fc {
    u32 unk0;
    struct UnkNode_0208e2fc *next; /* 0x04 */
    void (*fn)(struct UnkNode_0208e2fc *, u32); /* 0x08 */
    u32 arg; /* 0x0c */
    u8 prio; /* 0x10 */
    u8 unk11; /* 0x11 */
} UnkNode_0208e2fc;

typedef struct UnkStruct_02120404 {
    u32 unk0;       /* 0x00 */
    u32 unk4;       /* 0x04 */
    u32 unk8;       /* 0x08 */
    u32 unkC;       /* 0x0c */
    UnkNode_0208e2fc *head; /* 0x10 */
    u32 unk14;
    u32 unk18;
    u8 unk1C;       /* 0x1c */
    u8 pad1D[3];
    u32 unk20;      /* 0x20 sentinel */
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    u8 unk30;       /* 0x30 */
    u8 pad31[3];
    s32 unk34;      /* 0x34 */
    u8 unk38;       /* 0x38 */
    u8 pad39[3];
    void *unk3C;    /* 0x3c */
} UnkStruct_02120404;

#ifdef __cplusplus
}
#endif
#endif
