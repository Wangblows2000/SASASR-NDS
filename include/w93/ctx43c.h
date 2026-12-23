#ifndef W93_CTX43C_H
#define W93_CTX43C_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* typed view of the context in include/w31/ctx43c.h (sWork_dwc_friend) */
typedef struct { u32 w[3]; } UnkItem93_0212043c;

typedef struct UnkCtx93_0212043c {
    u32 unk0;
    u32 **unk4;     /* 0x04 */
    u32 unk8;       /* 0x08 */
    u32 unkC;
    u32 unk10;
    s32 count;      /* 0x14 */
    UnkItem93_0212043c *items; /* 0x18 */
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 unk1F;
    u32 unk20[0xf]; /* 0x20 */
    u32 *unk5C;     /* 0x5c */
} UnkCtx93_0212043c;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    UnkCtx93_0212043c *ctx; /* 0x0c */
} UnkStruct93_0212043c;

extern UnkStruct93_0212043c sWork_dwc_friend;

#ifdef __cplusplus
}
#endif
#endif
